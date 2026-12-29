"""Compile the supplied SpriteCollab Egg, attributed to Emboarger."""
from pathlib import Path
import hashlib, sys
import xml.etree.ElementTree as ET
from PIL import Image
p=(Path(sys.argv[1]) if len(sys.argv)>1 else Path.home()/'Downloads/SpriteCollab-master')/'sprite/0000/0004'
xml=ET.parse(p/'AnimData.xml')
frames=[];colors=[0];src=[]
for pose in ['Idle','Hop','Hurt']:
    a=xml.find(f'Anims/Anim[Name="{pose}"]')
    w,h=map(int,[a.findtext('FrameWidth'),a.findtext('FrameHeight')])
    path=p/(pose+'-Anim.png')
    im=Image.open(path).convert('RGBA')
    src.append('// '+path.name+' SHA256 '+hashlib.sha256(path.read_bytes()).hexdigest())
    for x in range(0,im.width,w):
        cell=im.crop((x,0,x+w,h))
        cell=cell.crop(cell.getbbox())
        pixels=[]
        for r,g,b,alpha in cell.getdata():
            if not alpha:pixels.append(0);continue
            c=(r>>3)<<11|(g>>2)<<5|b>>3
            if c not in colors[1:]:colors.append(c)
            pixels.append(colors.index(c,1))
        frames.append([*cell.size,*pixels])
assert len(frames)==17 and len(colors)<=16
out=['#pragma once','// SpriteCollab 0000/0004 Egg by Emboarger, PMDCollab_1. See Egg-Credits.md.',*src]
out.append('static const uint16_t eggPalette[]={'+','.join(map(str,colors))+'};')
for i,row in enumerate(frames):
    out.append('static const uint8_t eggPose'+str(i)+'[]={'+','.join(map(str,row))+'};')
out.append('static const uint8_t *const eggFrames[]={'+','.join('eggPose'+str(i) for i in range(len(frames)))+'};')
Path('main/egg_frames.inc').write_text('\n'.join(out)+'\n')
print(len(frames),len(colors),sum(map(len,frames)),[hex(x) for x in colors])
