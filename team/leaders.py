"""Extract battle facts only from locally saved PokemonDB gym pages. No images or page prose."""
import html,re,json
from pathlib import Path
groups='red-blue yellow gold-silver crystal ruby-sapphire emerald firered-leafgreen diamond-pearl platinum heartgold-soulsilver black-white - - black-white-2 x-y omega-ruby-alpha-sapphire sun-moon ultra-sun-ultra-moon lets-go-pikachu-eevee sword-shield - - brilliant-diamond-shining-pearl - scarlet-violet'.split()
types='normal fire water electric grass ice fighting poison ground flying psychic bug rock ghost dragon dark steel fairy'.split()
results={}
for g,slug in enumerate(groups,1):
 if slug=='-':continue
 page='kahunas-elitefour' if g in (17,18) else 'gymleaders' if g==20 else 'gymleaders-elitefour'
 path=Path('private/team-data/'+('frlg' if g==7 else slug)+'.html')
 leaders=[]
 for raw in path.read_text().split('class="infocard trainer-head"')[1:]:
  name=html.unescape(re.search('ent-name">([^<]+)',raw)[1]).replace('Liza & Tate','Tate & Liza')
  if 'rematch' in name:continue
  party=[]
  for e in raw.split('class="infocard trainer-pkmn"')[1:]:
   e=e.split('</div>')[0]
   species=int(re.search(r'#(\d+)</small>',e)[1]);level=int(re.search(r'Level (\d+)',e)[1])
   ty=[types.index(x) for x in re.findall(r'href="/type/(\w+)"',e)]
   assert 1<=len(ty)<=2,(species,e)
   party.append([species,level,*ty])
  assert 0<len(party)<=6
  if g==25:party[-1]=party[-1][:2]+[[11,4,3,2,0,13,10,5][len(leaders)]]
  leaders.append([name,party])
  if len(leaders)==(16 if g in (3,4,10) else 11 if g==11 else 10 if g==20 else 4 if g in (17,18) else 8):break
 results[g]={'source':f'https://pokemondb.net/{slug}/{page}','leaders':leaders}
Path('team/leaders.json').write_text(json.dumps(results,indent=1))
