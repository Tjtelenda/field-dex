"""Conservative route milestones, in typical guide order. Avoid one-time gifts,
fishing/horde/raid access assumptions and late-game zones in early picks.
"""
from pathlib import Path
import re,json,struct
def places(vg,store):
 text=Path('main/atlas.inc').read_text()
 labels=json.loads('['+text.split('={',1)[1].split('};',1)[0]+']')
 spots=[tuple(map(int,r)) for r in re.findall(r"\{(\d+),(\d+)\}",text)]
 ranges=[tuple(map(int,r)) for r in re.findall(r"\{(\d+),(\d+),(\d+),(\d+)\}",text)]
 paths={
 (1,2,7,19):'1 2 22 Viridian_Forest|3 4 Mt._Moon 24 25|5 6 11 Digletts_Cave|9 10 Rock_Tunnel 7 8 16|Pokemon_Tower 12 13 14 15 17 18 Safari_Zone| |Seafoam_Islands Pokemon_Mansion| |23 Victory_Road',
 (3,4,10):'29 30 31 46 Sprout_Tower|32 33 Union_Cave|Ilex_Forest 34 35 National_Park|36 37 Burned_Tower|38 39| |42 43|44 Ice_Path|45 26 27 Victory_Road|1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17 18 Digletts_Cave',
 (5,6,16):'101 102 103 104 Petalburg_Woods 116|Granite_Cave|110 117|111 112 Fiery_Path 113 114 Meteor_Falls Jagged_Pass| |118 119 120|121 Mt._Pyre|Shoal_Cave|Victory_Road',
 (8,9,23):'201 202 203 Oreburgh_Gate Oreburgh_Mine|204 Eterna_Forest|205 206 207 208|209 210 215 Lost_Tower|212 213|214 211|216 217|222|Victory_Road',
 (11,):'1 2 Dreamyard|3 Wellspring_Cave|Pinwheel_Forest|4 Desert_Resort|5 Cold_Storage|6 Chargestone_Cave|7 Celestial_Tower Twist_Mountain|8 Dragonspiral_Tower|Victory_Road',
 (14,):'19 20 Floccesy_Ranch|Virbank_Complex|Castelia_Sewers|4 Desert_Resort|5 16|6 Chargestone_Cave|7 Celestial_Tower|22|Victory_Road',
 (15,):'2 3 Santalune_Forest|4 5 6 7 8 Connecting_Cave|10 11 Reflection_Cave|12|13|14|15 16 Frost_Cavern|17 18 19|20 Victory_Road',
 (17,18):'1 2 3 Hauoli_Cemetery|4 5 6 7 8 Brooklet_Hill Lush_Jungle|10 11 12 13 14 15 16 17|Ancient_Poni_Path',
 (20,):'1 2 3 4 Galar_Mine|5|Galar_Mine_No._2|6|Glimwood_Tangle|7 8|9| |10',
 }
 off=[];packed=bytearray()
 for v,g in enumerate(vg):
  off.append(len(packed));poss={}
  route=next((s for k,s in paths.items() if g in k),'')
  if g==9:route=route.replace('208|209 210 215 Lost_Tower|212 213','208|209 210 215 Lost_Tower|212 213')
  order={}
  for b,block in enumerate(route.split('|')):
   for name in block.split():order['Route '+name if name.isdecimal() else name.replace('_',' ')]=b
  for i,j,k,n in ranges:
   if k!=v:continue
   for a,b in spots[j:j+n]:
    if labels[b] not in ('walk','overworld','yellow flowers','red flowers','purple flowers','rough terrain','overworld flying'):continue
    if labels[a] in order:poss[i]=min(poss.get(i,(99,'')),(order[labels[a]],labels[a]))
  # Additional confirmed, version-shared wild encounters for titles without atlas coverage.
  if g==23:
   for b,a,ids in [(0,'Route 201',[396,399]),(0,'Route 202',[403,401]),(0,'Route 203',[63]),(0,'Oreburgh Gate',[41,74]),(0,'Route 207',[66]),(0,'Route 204',[406]),(1,'Route 205',[418,422,417]),(1,'Eterna Forest',[92,427]),(2,'Route 206',[77,307]),(2,'Route 208',[54]),(2,'Route 209',[400,397]),(3,'Route 213',[278,418]),(6,'Route 216',[215,459,67])]:
    for i in ids:poss.setdefault(i,(b,a))
  if g==24:
   for a,ids in [('Aspiration Hill',[172,265,399,396,403,425]),('Horseshoe Plains',[77,133,268,418,439])]:
    for i in ids:poss[i]=(0,a)
  if g==30:
   for z,ids in enumerate([[659,661,179,16,664,13,172],[406,129,504,688,120,14],[25,667,669,672,674,677],[23,92,167,665,679],[17,63,69,309,543,544,662],[180,228,229,307,333,427]],1):
    for i in ids:poss[i]=(0 if z==1 else 1,'Wild Zone '+str(z))
  if g==25:
   for b,a,ids in [(0,'Poco Path',[915,917,921,661,924]),(0,'South 1',[54,183,194,280,926,973,278,761,438,96,333]),(0,'South 2',[179,928,50,322,396,922,23,415]),(1,'South 3',[74,296,403,821,950,958]),(2,'East 1',[183,325,81,58,928]),(3,'West 1',[322,281,48,928,331,307]),(5,'Glaseado Mountain',[215,459,361,613,872,225])]:
    for i in ids:
     if i not in (194,23,74,922,333,325,50,331,322,48,81,928,403,821,183,950):poss.setdefault(i,(b,a))
  for i,(b,location) in sorted(poss.items()):
   packed+=struct.pack('<HBH',i,b,store(location.upper()))
 off.append(len(packed));return off,packed
