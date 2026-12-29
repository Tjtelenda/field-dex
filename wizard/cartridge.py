"""Local Gen I party delivery. Only FlashGBX save RAM writes, never ROM writes."""
import argparse
import hashlib
import os
from pathlib import Path
import subprocess
import tempfile

EDITIONS = {
    '5ca7ba01642a3b27b0cc0b5349b52792795b62d3ed977e98a09390659af96b7b': 'Red',
    '2a951313c2640e8c2cb21f25d1db019ae6245d9c7121f754fa61afd7bee6452d': 'Blue',
    '8cbaa499397e4f1a679c992ea9382a2dd7942ab398b48c19829c2d9529de47bf': 'Yellow',
}
P = 0x2F2C
def require(ok, message):
    if not ok:
        raise ValueError(message)

def digest(data):
    return hashlib.sha256(data).hexdigest()

def merge(rom, save, member):
    title = EDITIONS.get(digest(rom))
    require(title, 'Unsupported cartridge revision')
    order = 0x410B0 if title == 'Yellow' else 266275
    def species(n):
        require(1 <= n <= 190 and 1 <= rom[order+n] <= 151, 'Invalid species')
        return rom[order+n]
    require(len(save)==32768 and sum(save[0x2598:0x3524])%256==255, 'Invalid save')
    count = save[P]
    require(1 <= count <= 5 and save[P+1+count]==255, 'Need a valid party with an empty slot')
    require(len(member)==69 and member[:3]==bytes([1,member[3],255]), 'Expected international .pk1')
    number = species(member[3])
    mon, ot, name = member[3:47], member[47:58], member[58:]
    require(1 <= mon[33] <= 100 and 0 < max(mon[8:12]) <= 165 and
            0 < int.from_bytes(mon[34:36],'big') <= 999 and mon[1:3] <= mon[34:36] and
            80 in ot and 80 in name, 'Invalid member data')
    for i in range(count):
        a = P+8+i*44
        species(save[a])
        require(save[P+1+i]==save[a] and 1<=save[a+33]<=100, 'Invalid target party')
        require((save[a],save[a+12:a+14],save[a+27:a+29])!=(mon[0],mon[12:14],mon[27:29]),
                'Possible duplicate in party')
    out = bytearray(save)
    out[P] += 1
    out[P+1+count:P+3+count] = bytes([mon[0],255])
    for offset,data in [(8,mon),(272,ot),(338,name)]:
        a=P+offset+count*len(data)
        out[a:a+len(data)]=data
    for base in (0x25A3,0x25B6):
        out[base+(number-1)//8] |= 1<<((number-1)%8)
    out[0x3523]=255-sum(out[0x2598:0x3523])%256
    return bytes(out), f'{title}  #{number}  Lv {mon[33]}  party slot {count+1}'

class Reader:
    def __init__(self, port):
        self.port = port
    def call(self, action, path):
        require(action in ('backup-rom','backup-save','restore-save'), 'Unknown operation')
        subprocess.run(['FlashGBX','--cli','--device-port',self.port,'--mode','dmg',
                        '--action',action,str(path.resolve())],check=True,timeout=240)
    def read(self, kind):
        with tempfile.TemporaryDirectory() as folder:
            path=Path(folder)/('cart.gb' if kind=='rom' else 'cart.sav')
            self.call('backup-'+kind,path)
            return path.read_bytes()
    def write(self, data):
        with tempfile.TemporaryDirectory() as folder:
            path=Path(folder)/'delivery.sav'
            store(path,data)
            self.call('restore-save',path)

def store(path,data):
    with path.open('xb') as f:
        f.write(data)
        f.flush()
        os.fsync(f.fileno())
    require(path.read_bytes()==data,'Local file verification failed')

def deliver(reader,member,folder,confirm=None):
    rom=reader.read('rom')
    save=reader.read('save')
    require(save==reader.read('save'),'Unstable cartridge reads')
    updated,summary=merge(rom,save,member)
    folder.mkdir(mode=0o700,parents=True,exist_ok=False)
    store(folder/'original.sav',save)
    store(folder/'proposed.sav',updated)
    store(folder/'checks.txt',(summary+'\n'+digest(rom)+'\n'+digest(save)+'\n'+digest(updated)+'\n').encode())
    print(summary,'\nPrivate backup',folder.resolve())
    if not confirm or confirm('Type WRITE to replace cartridge SRAM, anything else cancels: ')!='WRITE':
        print('No cartridge write.')
        return
    require(reader.read('rom')==rom and reader.read('save')==save,'Cartridge changed')
    reader.write(updated)
    require(reader.read('save')==updated and reader.read('save')==updated,
            'Readback mismatch. Stop and check the original backup before recovery.')
    print('Save verified twice. Do not reuse the exported file.')

if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('member',type=Path)
    p.add_argument('new_backup_directory',type=Path)
    p.add_argument('--port',required=True)
    p.add_argument('--write',action='store_true')
    a=p.parse_args()
    deliver(Reader(a.port),a.member.read_bytes(),a.new_backup_directory,input if a.write else None)
