from PIL import Image,ImageDraw,ImageFont
from pathlib import Path
f=Path('screens.raw').read_bytes()
def screen(i):
 b=f[32768*i:32768*(i+1)]
 return Image.frombytes('RGB',(128,128),b''.join(b[i:i+2][::-1] for i in range(0,len(b),2)),'raw','BGR;16')
a=Image.new('RGB',(920,1110),'#112231');d=ImageDraw.Draw(a)
ft=ImageFont.truetype('/System/Library/Fonts/Supplemental/Arial Bold.ttf',20)
d.text((22,12),'TELENDA LABS    /    FIELD DEX     +     AIPI LITE      •      SIMULATOR',fill='#ffdc98',font=ft)
for k,i in enumerate([0,1,2,3,4,5,6,7,9,10,11,12,13,14,15]):
 x=20+300*(k%3);y=54+210*(k//3)
 a.paste(screen(i).resize((192,192),0),(x,y))
 d.text((x+202,y+4),['Boot','Mic','Entry','Stats','Profile','Family','Types','Index','Menu','Type Lab','Dual','Power','Guide','Catch','Choices'][k],font=ft,fill='#9ce7e0')
a.save('../../outputs/AIPI-Field-Dex.png');a.resize((640,772)).save('proof.png')
