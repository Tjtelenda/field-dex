from pathlib import Path
from PIL import Image
here=Path(__file__).resolve().parent
src=(here/'../private/walk-mbed/handoff.rgb').read_bytes()
frames=[]
size=128*128*3
assert len(src)==size*488
for i in range(244):
 frame=Image.new('RGB',(260,128),'#171723')
 for j in range(2):
  off=(2*i+j)*size
  frame.paste(Image.frombytes('RGB',(128,128),src[off:off+size]),(132*j,0))
 frames.append(frame)
sheet=Image.new('RGB',(524,524),'#101520')
for i,k in enumerate([3,25,41,56,86,117,207,239]):
 sheet.paste(frames[k],(264*(i%2),132*(i//2)))
sheet.save(here/'../private/flight.png')
frames=[x.resize((520,256),0) for x in frames]
frames[0].save(here/'../../../outputs/Field-Walk-Transfer.gif',save_all=True,append_images=frames[1:],duration=[600 if i in (60,121,243) else 40 for i in range(244)],loop=0)
