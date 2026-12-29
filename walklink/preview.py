from pathlib import Path
from PIL import Image,ImageDraw
here=Path(__file__).resolve().parent
b=(here/'../private/walk-mbed/walk.rgb').read_bytes()
n=128*128*3
assert len(b)==12*n
sheet=Image.new('RGB',(3*272+16,2*300+48),'#14212d')
draw=ImageDraw.Draw(sheet)
draw.text((14,8),'FIELD WALK   /   ARTEMIS LEFT   +   AIPI RIGHT   /   SIMULATED PAIR   /   TEST CODE ONLY',fill='#cef3e4')
for j,label in enumerate(['01   MATCH BOTH CODES','02   PICK ON ARTEMIS','03   SAVE ON AIPI','04   WALK OFFLINE','05   SWITCH TO AN EGG','06   RETURN 175 STEPS']):
 x=12+(j%3)*272;y=36+(j//3)*300
 draw.text((x,y),label,fill='#ffce70')
 for k in range(2):
  i=j*2+1-k
  im=Image.frombytes('RGB',(128,128),b[i*n:(i+1)*n])
  sheet.paste(im.resize((128,128),0),(x+132*k,y+18))
# Compact vertical gutters
result=Image.new('RGB',(832,362),'#14212d')
result.paste(sheet.crop((0,0,832,190)),(0,0))
result.paste(sheet.crop((0,326,832,494)),(0,190))
result.resize((1664,724),0).save(here/'../../../outputs/Field-Walk-Simulator.png')
