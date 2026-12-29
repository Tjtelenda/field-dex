"""Encode small DEFLATE blocks, preserving alignment, values and tie order."""
from pathlib import Path
import struct,zlib,re
def build():
 data=bytearray();index=[];records=[]
 def flush():
  if not records:return
  payload=b''.join(records)
  c=zlib.compressobj(9,zlib.DEFLATED,-15)
  chunk=c.compress(payload)+c.flush()
  assert zlib.decompress(chunk,-15)==payload
  index.append((len(data),len(chunk),len(records),payload[2],zlib.crc32(payload)))
  data.extend(chunk);records.clear()
 for name in ('templates','voice_variants'):
  for line in Path('main/'+name+'.inc').read_text().splitlines():
   if not line.strip():continue
   values=list(map(int,re.findall(r'-?\d+',line)))
   assert len(values)==362
   if records and (len(records)==32 or records[0][2]!=values[1]):flush()
   records.append(struct.pack('<HB360bx',*values))
 flush()
 assert sum(row[2] for row in index)==2839
 with open('main/speech_blocks.inc','w') as f:
  print('static const struct {uint32_t offset;uint16_t len;uint8_t count,group;uint32_t hash;} voiceIndex[]={',file=f)
  for row in index:print('{%d,%d,%d,%d,%du},'%row,file=f)
  print('};\nstatic const uint8_t voiceBytes[]={',file=f)
  for i in range(0,len(data),36):print(','.join(map(str,data[i:i+36]))+',',file=f)
  print('};',file=f)
 print(len(data),len(index))
if __name__=='__main__':build()
