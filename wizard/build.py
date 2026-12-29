from pathlib import Path as P
import hashlib,json,base64,struct,zlib,zipfile
src=P('..') if P('../Dex-Fronts.csv').exists() else P('../../../outputs')
dst=src
def sector(n):
 b=struct.pack('<I',n)
 return b+b'\xff'*20+struct.pack('<II',2,zlib.crc32(b,0xffffffff))+b'\xff'*4064
data={k:P('../dist/'+v+'.bin').read_bytes() for k,v in dict(team='team',art='kit-art',archive='field',speech='srmodels',table='check-table').items()}
data.update(first=sector(1),second=sector(2),app=(P('../dist/telenda_field.bin') if src==P('..') else P('../build/telenda_field.bin')).read_bytes())
assert hashlib.sha256(data['app']).hexdigest()=='b81973cb0ad59b50af2660332d0144be0e0c1739860e771ee8924d268a071a6e'
assert 0<len(data['team'])<=0xa9000
assert len(data['art'])<0x200000 and len(data['archive'])<0x380000 and len(data['speech'])<0x300000
payload={k:[hashlib.sha256(v).hexdigest(),base64.b64encode(v).decode()] for k,v in data.items()}
bundle=P('esp.mjs').read_text()
import re
aliases=dict((b,a) for a,b in re.findall(r'(\w+) as (\w+)',bundle.split('export{')[-1]))
expose='globalThis.dexSerial={'+','.join(k+':'+aliases[k] for k in ('ESPLoader','Transport'))+'};'
script='const {ESPLoader,Transport}=globalThis.dexSerial;\nconst payload='+json.dumps(payload)+';\n'+P('core.mjs').read_text()+P('cartridges.mjs').read_text()+P('ui.js').read_text()
html=P('page.html').read_text()+'<script type=module>'+bundle+'\n'+expose+'</script><script type=module>'+script+'</script></html>'
assert html.count('</script>')==2
P('Install.html').write_text(html)
with zipfile.ZipFile(dst/'AIPI-Field-Dex-Installer.zip','w',compression=8) as z:
 for f in ['Install.html','cartridge.py','START-HERE.txt','LICENSES.txt']:z.write(f)
 for f in ['Cartridge-Delivery.md','Victory-Road.md','Trainer-Saves.md','Team-Builder.md','team/LICENSE-PokeAPI.md','Habitat-Guide.md','Walking-Expeditions.md','AIPI-Buttons.md','Voice-Lab.md','Egg-Credits.md']:z.write('../'+f,f)
 for f in ['Oak-Lesson.png','Victory-Road-Menu.png','Partner-Station.png','Dex-Pins.png','Dex-social.png','Walking-Expeditions.png']:
  z.write((src/'docs' if src==P('..') else dst)/f,'docs/'+f)
 for f in ['SpriteCollab-Credits.txt','SpriteCollab-License.md','Dex-Fronts.csv','Runner-Credits.csv']:
  z.writestr(f,b'\n'.join(line for line in (dst/f).read_bytes().splitlines() if not line.startswith(b'Source https://drive.google')))
