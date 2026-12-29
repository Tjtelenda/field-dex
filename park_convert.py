"""Convert the owner's local National Park WAV to 8k IMA. No audio included."""
from pathlib import Path
from array import array
import audioop, wave, math, sys
w=wave.open(sys.argv[1]);assert (w.getnchannels(),w.getframerate(),w.getsampwidth())==(1,16000,2)
s=array('h',w.readframes(w.getnframes()));k=29*16000;period=1697139
assert len(s)>k+period
for i in range(16000):
 f=.5-.5*math.cos(i*math.pi/15999)
 j=k-16000+i
 s[j+period]=round(s[j+period]*(1-f)+s[j]*f)
# Interpolate around the circular boundary, then decimate.
buf=s[k:k+period];size=848570
def sm(i):
 return (buf[(i-2)%period]+4*buf[(i-1)%period]+6*buf[i%period]+4*buf[(i+1)%period]+buf[(i+2)%period])/16
def sample(i):
 j,r=divmod(i*period,size)
 return round(sm(j)*(1-r/size)+sm(j+1)*(r/size))
pcm=array('h',(sample(i) for i in range(size)))
_,init=audioop.lin2adpcm(pcm.tobytes(),2,None)
ad,_=audioop.lin2adpcm(pcm.tobytes(),2,init)
test=audioop.adpcm2lin(ad,2,init)[0];x=array('h',test)
print('IMA bytes',len(ad),'secs',size/8000,'seam delta',abs(x[-1]-x[0]),'rms',audioop.rms(test,2))
assert abs(x[-1]-x[0])<2000
p=Path('main/owner_track.inc')
p.write_text('#define PARK_START %d\n#define PARK_INDEX %d\nstatic const uint8_t parkTrack[]={\n'%init+'\n'.join(','.join(map(str,ad[i:i+64]))+',' for i in range(0,len(ad),64))+'\n};\n')
