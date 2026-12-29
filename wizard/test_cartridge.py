"""Run with a supported private .gb, its .sav, and a different compatible .pk1."""
import sys
from pathlib import Path
from tempfile import TemporaryDirectory
from cartridge import P, deliver, merge
rom,save,member=[Path(x).read_bytes() for x in sys.argv[1:]]
class Mock:
    def __init__(self):
        self.writes=0
        self.ram=save
        self.corrupt=False
    def read(self,k):
        if k=='rom':return rom
        return b'' if self.corrupt and self.writes else self.ram
    def write(self,s):
        self.ram=s
        self.writes+=1
def rejects(fn):
    try:fn()
    except ValueError:return
    raise AssertionError('accepted invalid request')
with TemporaryDirectory() as d:
    base=Path(d)
    device=Mock()
    deliver(device,member,base/'preview')
    deliver(device,member,base/'cancel',lambda q:'no')
    assert not device.writes
    deliver(device,member,base/'sent',lambda q:'WRITE')
    s=device.ram
    assert device.writes==1 and s[P]==save[P]+1 and sum(s[0x2598:0x3524])%256==255
    assert (base/'sent/original.sav').read_bytes()==save
    assert s[:0x25a3]==save[:0x25a3] and s[0x3524:]==save[0x3524:]
    rejects(lambda:merge(rom,s,member))
    rejects(lambda:merge(rom,save[:-1],member))
    rejects(lambda:merge(rom,save,member[:-1]))
    rejects(lambda:merge(rom[:-1],save,member))
    full=bytearray(save);full[P]=6;full[0x3523]=(255-sum(full[0x2598:0x3523]))%256
    rejects(lambda:merge(rom,full,member))
    device=Mock();device.corrupt=True
    rejects(lambda:deliver(device,member,base/'bad',lambda q:'WRITE'))
    device=Mock()
    def swap(q):
        device.ram=b''
        return 'WRITE'
    rejects(lambda:deliver(device,member,base/'swap',swap))
    assert not device.writes
print('PASS preview cancel append readback backup duplicate full corrupt swap')
