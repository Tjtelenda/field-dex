import csv,collections,unicodedata,re,json
def rows(f):
 return list(csv.reader(open('private/csv/'+f+'.csv')))[1:]
def clean(s):
 return re.sub('[^a-zA-Z0-9 ./-]','',unicodedata.normalize('NFKD',s)).strip()
v={int(r[0]):r[2].replace('-',' ') for r in rows('versions')}
area={r[0]:r[1] for r in rows('location_areas')}
loc={r[0]:clean(r[2]) for r in rows('location_names') if r[1]=='9'}
slot={r[0]:int(r[2]) for r in rows('encounter_slots')}
method={int(r[0]):r[1].replace('-',' ') for r in rows('encounter_methods')}
places=collections.defaultdict(set)
for _,ver,a,s,p,lo,hi in rows('encounters'):
 ver=int(ver);p=int(p);l=area[a]
 if p>1025 or l not in loc:continue
 places[ver,p].add((loc[l],method[slot[s]]))
print(len(places),sum(map(len,places.values())),max(map(len,places.values())))
from guide import *
v.update({10:'fire red',11:'leaf green',15:'heart gold',16:'soul silver',21:'black two',22:'white two',35:'armor sword',36:'tundra sword',50:'armor shield',51:'tundra shield',42:'teal scarlet',43:'indigo scarlet',52:'teal violet',53:'indigo violet'})
names=sorted(set(x for r in places.values() for pair in r for x in pair))
keys=list(sorted(places));idx=0
with open('main/atlas.inc','w') as out:
 def emit(s):print(s,file=out)
 emit('static const char *const labels[]='+json.dumps(names).replace('[','{').replace(']','}')+';')
 emit('static const uint16_t spots[][2]={')
 for key in keys:
  for l,m in sorted(places[key]):emit('{%d,%d},'%(names.index(l),names.index(m)))
 emit('};\nstatic const struct {uint16_t species,start;uint8_t game,count;} ranges[]={')
 for key in keys:
  emit('{%d,%d,%d,%d},'%(key[1],idx,key[0],len(places[key])));idx+=len(places[key])
 assert idx<65536
 emit('};\nstatic const struct {const char *name;int route;int covered;} games[]={')
 for i in range(1,54):emit('{"%s",%d,%d},'%(v[i],games.get(i,-1),any(k[0]==i for k in keys)))
 emit('};\nstatic const struct {const char *town,*hint;} routes[][10]={')
 for path in paths:
  emit('{'+','.join('{"%s","%s"}'%tuple(x.split(':')) for x in path.split('|'))+'},')
 emit('};')
