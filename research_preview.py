from PIL import Image
from pathlib import Path
def frames(f):
 b=Path(f+'.raw').read_bytes()
 for i in range(0,len(b),32768):
  p=b[i:i+32768]
  yield Image.frombytes('RGB',(128,128),b''.join(p[k:k+2][::-1] for k in range(0,len(p),2)),'raw','BGR;16')
a=Image.new('RGB',(6*136+8,5*136+8),'#152330')
for j,img in enumerate(frames('research')):a.paste(img,(8+j%6*136,8+j//6*136))
a.save('contact.png');a.resize((1648,1376),0).save('../../outputs/AIPI-Field-Research.png')
seq=[im.resize((256,256),0) for im in frames('dash')]
seq[0].save('../../outputs/Skyline-Run.gif',save_all=True,append_images=seq[1:],duration=40,loop=0)
a=Image.new('RGB',(416,416),'#152330')
for j,img in enumerate(frames('index')):a.paste(img,(8+j%3*136,8+j//3*136))
a.resize((832,832),0).save('../../outputs/AIPI-Index.png')
