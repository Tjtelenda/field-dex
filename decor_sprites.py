"""Original 13px handheld diorama tiles. Each row uses four 3-bit colors and an ink outline."""
from pathlib import Path
sprites=[]
def icon(name,pal,s):
 rows=s.strip().splitlines()
 assert len(rows)<=13 and len(pal)==6,name
 rows=['']*(13-len(rows))+rows
 assert max(map(len,rows))<=13, name
 pixels=['.'*((13-len(r))//2)+r+'.'*((14-len(r))//2) for r in rows]
 sprites.append((name,pal,[int(''.join(str('.#123456'.index(c)) for c in r),8) for r in pixels]))
icon('Bounce Ball',[0xffff,0xdefb,0xf945,0xc886,0xfd0f,0xff03],'''
#####
##33333##
#31153334#
#311533334#
#3553333344#
#3333###444#
#####111#####
#1111#12#11#
#1111###112#
#111111122#
#2111222#
##222##
#####''')
icon('Echo Bell',[0xffff,0xffaf,0xf621,0xdb22,0x88a0,0xe141],'''
###
#2#3#
#######
#6116666#
#6666444#
#22333#
#1122334#
#12223334#
#232223334#
#2233233344#
#11122223344#
######5######
#4#''')
icon('Prism Lamp',[0xffff,0x8fff,0x15fd,0x3255,0xc2bd,0xff0c],'''
#
#1#
#123#
#12235#
#1112355#
#12235554#
#22335544#
#2335444#
#35444#
#544#
#6#
#66566#
#########''')
icon('Bubble Pool',[0xffff,0x9fff,0x17ff,0x33f9,0xd508,0x916a],'''
#######
###23343###
#12133333334#
#51222113334#
#55551122555#
#65#55555#56#
#65#55555#56#
#666666666#
#########''')
icon('Berry Bush',[0xbfa4,0x5667,0x1445,0xf949,0xffd3,0x91e2],'''
##..###
#11##121#
#11122112#
#22#442122#
#112#54222##
#4#1223224#2#
#54222234432#
#332#44#2333#
#33#54#333#
##33333##
#5555555#
#566666#
######''')
icon('Story Book',[0xfffc,0xffb1,0xadda,0xaa2a,0xec06,0xf341],'''
###...###
#111#.#111#
#11112#11112#
#13312#13312#
#11112#11112#
#13112#13312#
#11112#11112#
#13312#11312#
#11112#11112#
#44442#44444#
#66666566666#
#####5#####
###''')
icon('Rare Candy',[0xffff,0xa7ff,0x2ddf,0x443b,0x2113,0xfed9],'''
#...#
#1##2#
#2213#
#333#
######33#
#111223###
#1122334#
#1223334#
#2333444#
###34445#
#13#####
#223#
#..#''')
def jewel(name,lighting):
 icon(name,lighting,'''
#####
##11122##
#11222233#
#111223333#
#1112333344#
#1233663344#
#1236##6344#
#2233663445#
#233334455#
#33444555#
##45555##
#####''')
jade=[0xf7ff,0x97ef,0x064e,0x04b1,0x022c,0xffc5]
ruby=[0xffff,0xfdac,0xf964,0xc905,0x80c6,0xff47]
sapphire=[0xffff,0x87ff,0x145f,0x2239,0x1034,0x27ff]
silver=[0xffff,0xe7ff,0x9dfb,0x5338,0x2951,0xb7ff]
sunbow=[0xfffc,0xff67,0xfa63,0xe911,0x8159,0x477a]
gold=[0xfffe,0xff69,0xfcc4,0xd204,0x9142,0xd0f2]
def wing(name,pal):
 icon(name,pal,'''
###
#12#
##123#
#11223#
#112#23#
##112323#
#1122324#
#122324#
#22324#
##36##
#65#
#5#
#''')
def flute(name,pal):
 icon(name,pal,'''
###
#121#
#323#
#132#
#324#
#132#
#323#
#132#
#324#
#12234#
#1222234#
#6666666#
#######''')
def crest(name,pal):
 icon(name,pal,'''
#
#2#
#..#13#..#
#1#.#13#.#1#
#12#123#12#
#22333223#
##23632##
#34643#
#44344#
#555#
#25#
#6#
#''')
jewel("Jade Orb",jade)
wing("Silver Wing",silver)
jewel("Red Orb",ruby)
jewel("Blue Orb",sapphire)
wing("Rainbow Wing",sunbow)
flute("Time Flute",jade)
crest("Thunder Crest",gold)
crest("Ice Crest",silver)
jewel("Griseous Orb",gold)
sprites.append(('Aurora Bell',[0xffff,0x9fff,0x36df,0x63df,0x409c,0xde3f],sprites[1][-1]))
icon('Wish Tag',gold,'''
#
#2#
#12#
####233####
#1112233333#
#112223334#
#2222333#
#22343344#
#23###44#
#3#...#4#
#...#...#
#6#
#''')
icon('Gene Core',[0xffff,0xf51e,0xe1fa,0x8139,0x50b2,0x07ff],'''
#######
#1222334#
#6#12#6#
#62#36#
#1262#
#26#
#36#
#243#
#23124#
#361#25#
#6#43#6#
#4422234#
#######''')
icon("Old Sea Map",[0xffff,0xffb1,0xcce8,0x99c1,0x1cdf,0xe923],'''
#####
##12211####
#2233322213#
#215555523#
#215522223#
#222233223#
#223262623#
#233226223#
#323262623#
#332222223#
###444#####
###''')
flute("Azure Flute",sapphire)
crest('Flame Crest',ruby)
for name,pal in [('Storm Fang',gold),('Ember Fang',sunbow)]:
 icon(name,pal,'''
#######
#633336#
#6222226#
#4444444#
#122223#
#12223#
#12223#
#1223#
#123#
#13#
#1#
##
''')
for name,pal in [('Stone Seal',gold),('Frost Seal',sapphire),('Steel Seal',silver)]:
 icon(name,pal,'''
#######
##1222222##
#1133333334#
#1366333664#
#1366333664#
#1333663334#
#1333663334#
#1366333664#
#2366333664#
#2333333334#
##4444444##
#######
''')
wing('Rose Wing',[0xffff,0xffbe,0xfbb6,0xd114,0x80ad,0xff06])
wing('Cobalt Wing',sapphire)
jewel('Adamant Orb',silver)
jewel('Lustrous Orb',[0xffff,0xfebf,0xc49f,0x997d,0x580e,0xfef3])
assert len(sprites)==31
with Path("main/decor_tiles.inc").open("w") as out:
 print('// Original handheld decor tiles. See decor_sprites.py. Candy occupies the last index.', file=out)
 print('static const struct {uint16_t pal[6]; uint8_t data[85];} decorTiles[]={',file=out)
 for name,pal,rows in sprites[:6]+sprites[7:]+sprites[6:7]:
  nibbles=[int(char) for row in rows for char in format(row,'013o')]+[0]
  data=[x<<4|y for x,y in zip(nibbles[::2],nibbles[1::2])]
  print('{{'+','.join(hex(c) for c in pal)+'},{'+','.join(map(str,data))+'}}, // '+name,file=out)
 print('};',file=out)
