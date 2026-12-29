"""Compile the player's supplied FireRed/LeafGreen atlas to opaque RGB565 runs."""
from pathlib import Path
import sys,hashlib
from PIL import Image
path=Path(sys.argv[1]);p=Image.open(path).convert("RGB")
assert p.size==(673,638)
out=['// Player Sprites, FireRed / LeafGreen. User-supplied sheet, SHA256 '+hashlib.sha256(path.read_bytes()).hexdigest(),'#pragma once']
def frame(name,x,y,w,h):
 runs=[]
 for j in range(h):
  i=0
  while i<w:
   c=p.getpixel((x+i,y+j));k=i+1
   while k<w and p.getpixel((x+k,y+j))==c:k+=1
   if c!=(255,127,39):
    r,g,b=c;v=(r>>3)<<11|(g>>2)<<5|(b>>3)
    runs.extend([i,j,k-i,v&255,v>>8])
   i=k
 out.append('static const uint8_t '+name+'[]={'+','.join(map(str,runs))+',255};')
frame('redBack',27,241,36,48)
frame('redFull',342,225,64,64)
for i in range(3):frame('redRun'+str(i),68+i*17,141,16,32)
for i,y in enumerate([75,141,42,108]):frame('redWalk'+str(i),8,y,16,32)
for i in range(4):frame('redFish'+str(i),236+33*i,141,32,32)
frame('leafBack',19,507,36,49)
frame('leafFull',342,492,64,64)
for i in range(3):frame('leafRun'+str(i),68+i*17,408,16,32)
for i,y in enumerate([342,408,309,375]):frame('leafWalk'+str(i),8,y,16,32)
for i in range(4):frame('leafFish'+str(i),236+33*i,408,32,32)
Path('main/red_frames.inc').write_text('\n'.join(out)+'\n')
