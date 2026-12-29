from guide import *
import csv,re
games_voice={}
for line in open('main/atlas.inc'):
 m=re.match(r'^\{"([a-z 0-9]+)",-?\d+,\d\},',line)
 if m:games_voice[len(games_voice)+1]=m[1]
assert len(games_voice)==53
extra={6000:'where to catch',6001:'game guide',6002:'choose game',6003:'next step',6004:'previous step'}
for n,name in games_voice.items():
 extra[6100+n]='pokemon '+name
 if n in games:
  g=games[n]
  for j,s in enumerate(paths[g].split('|')):
   t=s.split(':')[0].lower()
   extra[7000+n*10+j]='pokemon '+name+' i beat '+t+('' if g in (8,10) else ' city gym')
for j,s in enumerate(paths[2].split('|')):
 if j!=3:extra[8000+j]='pokemon emerald i beat '+['roxanne','brawly','wattson','','flannery','norman','winona','tate and liza','juan'][j]
extra[8010]='pokemon emerald i beat falbor city gym'
