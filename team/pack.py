"""From AIPI source root: python3 team/pack.py private/team-data
Read factual CSV data only. No network calls. See Team-Builder.md for sources.
"""
from pathlib import Path
import csv,struct,collections,re,sys,json,unicodedata,zlib,hashlib
basedir=Path(__file__).resolve().parent
data=Path(sys.argv[1]) if len(sys.argv)>1 else Path('private/team-data')
def rows(name):
 with (data/(name+'.csv')).open(encoding='utf-8',newline='') as f:yield from csv.DictReader(f)
def clean(t):
 t=unicodedata.normalize('NFKD',t).encode('ascii','ignore').decode().upper().replace('%',' PCT').replace('$EFFECT_CHANCE','CHANCE')
 t=re.sub(r'\{[^}]*\}', '', t)
 return ' '.join(re.sub("[^A-Z0-9 /.'?#:+-]",' ',t).split())
def u8(x):return int(x or 0)
def pack(fmt,*x):return struct.pack('<'+fmt,*x)
def words(a):return b''.join(pack('I',x) for x in a)
def shorts(a):return b''.join(pack('H',x) for x in a)
types=[0,0,6,9,7,8,12,11,13,16,1,2,4,3,10,5,14,15,17]
groups=[0]+[int(r['version_group_id']) for r in rows('versions') if int(r['id'])<=53]
assert len(groups)==54
ed=re.findall(r'\{(book_\w+|0),\d+\}',Path('main/books.inc').read_text())
assert len(ed)==53
vg=[0]+[g if e!='0' else 0 for g,e in zip(groups[1:],ed)]
gset=sorted(set(vg)-{0})
assert len(gset)==22
order={int(r['id']):int(r['order']) for r in rows('version_groups')}
moves={int(r['id']):r for r in rows('moves') if int(r['id'])<=920}
names={int(r['move_id']):clean(r['name']) for r in rows('move_names') if r['local_language_id']=='9'}
effects={u8(r['move_effect_id']):clean(r['short_effect']) for r in rows('move_effect_prose') if r['local_language_id']=='9'}
extra={int(x.split()[0]):clean(x.split(' ',1)[1]) for x in (basedir/'modern_effects.txt').read_text().splitlines()}
ch=collections.defaultdict(list)
for r in rows('move_changelog'):ch[int(r['move_id'])].append(r)
learn=[{} for i in range(1026)]
available=[0]*921
source_count=0
for r in rows('pokemon_moves'):
 i,g,j,k,l=map(int,[r[t]for t in ('pokemon_id','version_group_id','move_id','pokemon_move_method_id','level')])
 if i>1025 or g not in gset:continue
 assert j in moves and k<=13 and l<=100 and (k==1 or not l),(i,g,j,k,l)
 mask=1<<g
 learn[i][j,k,l]=learn[i].get((j,k,l),0)|mask
 available[j]|=mask
 source_count+=1
masks=sorted({mask for moveset in learn for mask in moveset.values()})
assert len(masks)<1024
idx={v:i for i,v in enumerate(masks)}
entries=bytearray();start=[]
for moveset in learn:
 start.append(len(entries))
 for (j,k,l),mask in sorted(moveset.items()):
  v=j|(k<<10)|(idx[mask]<<14)
  entries+=v.to_bytes(3,'little')
  if k==1:entries.append(l)
start.append(len(entries));print('Learnsets',len(entries),source_count,len(masks))
strings=bytearray();indices={}
def store(s):
 if s not in indices:
  indices[s]=len(strings);strings.extend(s.encode('ascii')+b'\0')
 assert len(strings)<65536
 return indices[s]
# Most changes only affect a handful of editions. Index exceptional rows by move.
meta=bytearray();changes=bytearray();byid=[0]
def stats(j,r):
 t=types[u8(r["type_id"])] if u8(r["type_id"])<=18 else 255
 description=extra[j] if j in extra else effects[u8(r['effect_id'])]
 return pack('BBBBH',t,u8(r['power']),u8(r['accuracy']),u8(r['pp']),store(description))
for j in range(1,921):
 byid.append(len(changes));r=moves[j]
 changes_by_group=collections.defaultdict(int)
 current=stats(j,r)
 for g in gset:
  if not available[j]&(1<<g):continue
  past=r.copy()
  for p in sorted(ch[j],key=lambda x:-order[u8(x['changed_in_version_group_id'])]):
   if order[g]<order[u8(p['changed_in_version_group_id'])]:
    for k,v in p.items():
     if v:past[k]=v
  patch=stats(j,past)
  if patch!=current:changes_by_group[patch]|=1<<g
 for patch,mask in changes_by_group.items():changes+=pack('I',mask)+patch
 meta+=pack('HIBB',store(names[j]),available[j],u8(r['damage_class_id']),u8(r['generation_id']))+current
byid.append(len(changes))
machines=[{}for i in range(921)]
items={u8(r['id']):r['identifier'].upper() for r in rows('items')}
for r in rows('machines'):
 g=u8(r['version_group_id']);j=u8(r['move_id'])
 if g in gset and j<=920:
  txt=items[int(r['item_id'])]
  assert len(txt)<=8
  machines[j][g]=store(txt)
machine=bytearray();mpos=[]
for d in machines:
 mpos.append(len(machine))
 for g,txt in sorted(d.items()):machine+=pack('BH',g,txt)
mpos.append(len(machine))
# Game version -> challenge index. No invented gym for games without gyms.
leaders=json.loads((basedir/'leaders.json').read_text())
prompts={9000:['team builder','my team'],9001:['gym help','gym leaders'],9002:['move dex','find a move']}
gymno={};gyms=bytearray();gympos=[]
for v,g in enumerate(vg):
 gympos.append(len(gyms))
 if str(g) not in leaders:continue
 for name,party in leaders[str(g)]['leaders']:
  if v==17 and name=='Iris' or v==18 and name=='Drayden' or v==33 and name in ['Allister','Melony'] or v==34 and name in ['Bea','Gordie']:continue
  text=clean(name.replace(' & ',' AND '))
  said=text.lower().replace('lt.','lieutenant')
  if text not in gymno:
   code=9010+len(gymno);gymno[text]=code;prompts[code]=[said,'what should i use against '+said]
  a=pack('HHB',gymno[text],store(text),len(party))
  for i,lv,t,*other in party:
   if g<=14:
    if t==17:t=0
    if other==[17] or (g<=2 and other==[16]):other=[]
   a+=pack('HBBB',i,lv,t,other[0]if other else 255)
  gyms+=a.ljust(35,b'\0')
gympos.append(len(gyms))
# Wild encounters by earliest confirmed checkpoint on a conservative route list.
from places_by_badge import places
wild,areas=places(vg,store)
chunks=[bytes(vg),words(masks),words(start),entries,meta,shorts(byid),changes,shorts(mpos),machine,shorts(gympos),gyms,shorts(wild),areas,strings]
head=8+4*len(chunks)
buf=bytearray(b'TMDX0001')+words(head+sum(map(len,chunks[:i])) for i in range(len(chunks)))+b''.join(chunks)
print('Chunks',[len(x)for x in chunks], 'bytes',len(buf),'crc',hex(zlib.crc32(buf)))
assert len(buf)<=540672
Path('dist/team.bin').write_bytes(buf)
Path('main/team_pack.h').write_text('#pragma once\n#define TEAM_SIZE %du\n#define TEAM_CRC 0x%08xu\n#define TEAM_MAGIC "TMDX0001"\n'%(len(buf),zlib.crc32(buf)))
Path('main/team_voice.inc').write_text(''.join('{%d,11,"%s"},\n'%(k,phrase) for k,v in prompts.items() for phrase in v))
print(sum(map(len,prompts.values())),'voice lines')
