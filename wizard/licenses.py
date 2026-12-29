exec(open('fetch.py').read().split("pull('esptool-js'")[0])
from pathlib import Path
lic='Espressif esptool-js 0.8.1, https://github.com/espressif/esptool-js (unmodified npm bundle embedded in Install.html)\n'+Path('node_modules/esptool-js/LICENSE').read_text()
for name,v in [('pako','2.1.0'),('atob-lite','2.0.0'),('esp-flasher-stub','1.5.0')]:
 pull(name,v)
 lic+='\n'+name+' https://www.npmjs.com/package/'+name+'\n'
 for f in (Path('node_modules')/name).glob('*'):
  if f.name.lower().startswith(('license','licence','copying','notice')) and f.is_file():lic+=f.read_text()
Path('LICENSES.txt').write_text(lic)
