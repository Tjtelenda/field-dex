import subprocess,json,base64,hashlib,tarfile,io,pathlib
def get(url):return subprocess.check_output(['curl','-fsSL',url])
def pull(name,v):
 d=json.loads(get('https://registry.npmjs.org/'+name+'/'+v))
 b=get(d['dist']['tarball']);assert 'sha512-'+base64.b64encode(hashlib.sha512(b).digest()).decode()==d['dist']['integrity']
 dest=pathlib.Path('node_modules')/name
 for m in (t:=tarfile.open(fileobj=io.BytesIO(b))).getmembers():
  if m.isfile() and m.name.startswith('package/') and '..' not in m.name:
   f=dest/m.name[8:];f.parent.mkdir(exist_ok=True,parents=True);f.write_bytes(t.extractfile(m).read())
 print(name,d['version'],d.get('license'))
pull('esptool-js','0.8.1')
