"""Generate a local, synthetic ASR input, no microphone or network."""
from pathlib import Path
import subprocess,tempfile,wave,struct
import sys
question=len(sys.argv)>1
with tempfile.TemporaryDirectory() as tmp:
 p=Path(tmp)
 subprocess.run(['say','-v','Samantha','-r','145','-o',str(p/'sample.aiff'),'What is good against Pikachu' if question else 'Pikachu'],check=True)
 subprocess.run(['afconvert',str(p/'sample.aiff'),str(p/'test.wav'),'-f','WAVE','-d','LEI16@16000','-c','1'],check=True)
 with wave.open(str(p/'test.wav')) as f:
  assert (f.getnchannels(),f.getsampwidth(),f.getframerate())==(1,2,16000)
  samples=struct.unpack('<%dh'%f.getnframes(),f.readframes(f.getnframes()))
 assert 2000<len(samples)<64000 and max(samples)>300
 Path('main/question.inc' if question else 'main/probe.inc').write_text('static const int16_t example[]={\n'+','.join(map(str,samples))+'};\n')
