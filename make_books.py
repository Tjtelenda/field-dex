from pathlib import Path
import json,re,textwrap,unicodedata
from early_guides import guides as a
from mid_guides import guides as b
from late_guides import guides as c
groups='rb rb y gs gs c rs rs e frlg frlg dp dp pt hgss hgss bw bw - - b2w2 b2w2 xy xy oras oras sm sm usum usum lg lg swsh swsh - - bdsp bdsp pla sv sv - - - - - za - - - - - -'.split()
assert len(groups)==53
allbooks={**a,**b,**c}
assert set(groups)-{'-'}==set(allbooks)
def normal(s):
 s=s.replace('♀',' F').replace('♂',' M').replace('×','X').replace('&',' AND ').replace('→',' TO ').replace('’',"'").replace('–','-').replace('—',' - ').replace(';', '.').replace('!','.').replace('(','- ').replace(')','').replace('%',' PCT').replace('~','ABOUT ').replace('=',' IS ').replace(' + ',' + ')
 s=''.join(x for x in unicodedata.normalize('NFD',s) if not unicodedata.combining(x)).upper()
 s=' '.join(s.split())
 assert re.fullmatch("[A-Z0-9 /.:#',>?+-]+",s),s
 return s
def pages(body):
 lines=textwrap.wrap(normal(body),20,break_on_hyphens=False)
 out=[]
 while lines:
  n=min(7,len(lines))
  if len(lines)>7:
   n=next((j for j in (7,6,5) if lines[j-1].endswith('.') and len(lines)-j>=2),6 if len(lines)==8 else 7)
  out.append('\n'.join(lines[:n]));lines=lines[n:]
 assert 0<len(out)<16
 return out
buf=[];entries=[];pg=[]
for key,chapters in allbooks.items():
 assert 1<len(chapters)<255
 buf.append('static const Chapter book_'+key+'[]={')
 for title,body in chapters:
  title=normal(title)
  assert len(title)<=20,title
  chunks=pages(body)
  buf.append('{%s,%d,%d},'%(json.dumps(title),len(pg),len(chunks)))
  pg.extend(chunks)
 buf.append('};')
for key in groups:
 entries.append('{0,0}' if key=='-' else '{book_%s,%d}'%(key,len(allbooks[key])))
buf+=['static const Edition editions[]={',','.join(entries),'};','static const char *const pagesText[]={',',\n'.join(map(json.dumps,pg)),'};']
Path('main/books.inc').write_text('\n'.join(buf)+'\n')
print(len(allbooks),len(groups)-groups.count('-'),sum(map(len,allbooks.values())),len(pg),sum(map(len,pg)))
