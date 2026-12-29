from pathlib import Path
import re,hashlib,struct,collections,unicodedata,csv
def load(n):
 s=Path('main/field_'+n+'.inc').read_text()
 return bytes(map(int,re.findall(r'\d+',s.split('{',1)[1])))
d=load('data');a=load('sound');c=load('chart')
assert len(a)==1025*2240 and len(d)==262464+1025*1024 and len(c)==41000
def name(b):return b.split(b'\0')[0].decode()
names=[]
for i in range(1025):
 r=d[64+i*256:320+i*256];idx=int.from_bytes(r[250:252],'little')
 assert int.from_bytes(r[:2],'little')==i+1 and idx<1025 and r[3]<18
 names.append(name(r[30:50]))
print('names',len(set(names)),max(map(len,names)))
print([(i+1,n) for i,n in enumerate(names) if not n.isalpha() or not n.isascii()])
print('sprites',sum(any(d[262464+i*1024:262976+i*1024]) for i in range(1025)),'clips',sum(any(a[i*2240:(i+1)*2240]) for i in range(1025)),len(set(a[i*2240:(i+1)*2240] for i in range(1025))))
print('generations',collections.Counter(c[18::40]))
import zlib
names[28]='Nidoran F';names[31]='Nidoran M'
assert len(set(names))==1025
fix={669:'flabebe',29:'nidoran female',32:'nidoran male',83:'far fetched',122:'mister mime',233:'porygon two',250:'ho oh',439:'mime junior',474:'porygon zee',865:'sir fetched',866:'mister rime'}
alias={1:'bulba sore',2:'ivy sore',3:'venus sore',4:'char man der',5:'char million',6:'char iz ard',7:'squirt all',8:'war turtle',9:'blast toys',25:'pea ka chew',26:'rye chew',39:'jiggly puff',52:'meow th',54:'sigh duck',94:'gang gar',95:'onyx',129:'magic carp',130:'gary dose',133:'ee vee',143:'snore lax',149:'dragon night',150:'mew two',152:'chick oh ree ta',155:'sin da quill',158:'toe toe dial',175:'toe guh pee',197:'um bree on',249:'loo gee uh',252:'tree co',255:'torch chick',258:'mud kip',282:'guard eh voir',384:'ray quay za',448:'loo car ee oh',493:'ar key us',658:'gren ninja',778:'mimic you',906:'sprig uh tee toe'}
numbers='zero one two three four five six seven eight nine'.split()
cmd=['next entry','previous entry','play cry','show stats','show profile','show family','show weakness','show entry','next generation','previous generation','number search','quiet mode','sound on','help','repeat cry']+['generation '+w for w in numbers[1:]]+numbers+['look up','clear number','cancel','next page','first entry','surprise me','volume up','volume down','back']
rows=[]
for gen in range(1,10):
 phrases={}
 for idx,n in enumerate(names,1):
  if c[(idx-1)*40+18]!=gen:continue
  for text in [fix.get(idx,re.sub('[^a-z]+',' ',n.lower()).strip()),alias.get(idx)]:
   if text:
    assert text not in phrases and text not in cmd and re.fullmatch('[a-z ]{2,45}',text)
    phrases[text]=idx
 for j,text in enumerate(cmd):phrases[text]=1100+j
 for phrase,idx in list(phrases.items()):
  if idx<=1025:phrases['what is good against '+phrase]=2000+idx
 phrases['type mode']=3500
 assert len(phrases)<400
 for j,(k,v) in enumerate(phrases.items()):rows.append((gen,j+1,k,v))
 print('bank',gen,len(phrases))
types='normal fire water electric grass ice fighting poison ground flying psychic bug rock ghost dragon dark steel fairy'.split()
pairs=[('what is good against '+a+(' '+b if i!=j else ''),4000+i*18+j) for i,a in enumerate(types) for j,b in enumerate(types)]
pairs.extend([('back',1142),('name mode',1142),('show entry',1107)])
rows.extend((10,j+1,k,v) for j,(k,v) in enumerate(pairs))
with open('commands.csv','w') as f:
 w=csv.writer(f);w.writerow(['bank','local_id','phrase','action_or_dex']);w.writerows(rows)
out=bytearray(d)
for i,n in enumerate(names):out[94+i*256:114+i*256]=n.encode().ljust(20,b'\0')
out+=c+a
assert len(out)<4194304
Path('field.bin').write_bytes(out)
lines=['#define ARCHIVE_SIZE %d'%len(out),'#define ARCHIVE_CRC 0x%08xu'%zlib.crc32(out),'static const struct {unsigned short id;unsigned char bank;const char *text;} vocabulary[]={']
lines+=['{%d,%d,"%s"},'%(v,g,t) for g,j,t,v in rows]
Path('main/banks.h').write_text('\n'.join(lines+['};'])+'\n')
