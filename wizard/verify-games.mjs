// node verify-games.mjs [private English .gb files ...]
import fs from 'node:fs'
import assert from 'node:assert/strict'
const src=['core.mjs','cartridges.mjs'].map(f=>fs.readFileSync(f,'utf8')).join('\n')
const {titles,bankInfo,gamePlan,gameFile,readGameFile,exportMember,moveMember,crc32,packGame,identifyGame,snapshot,unpack,apply,app,archive,art,saves,cartridge,gameRanges}=await import('data:text/javascript;base64,'+Buffer.from(src+'\nexport {titles,bankInfo,gamePlan,gameFile,readGameFile,exportMember,moveMember,crc32,packGame,identifyGame,snapshot,unpack,apply,app,archive,art,saves,cartridge,gameRanges}').toString('base64'))
const mem=new Uint8Array(1<<24).fill(255),read=async(a,n)=>mem.slice(a,a+n)
const write=parts=>apply(parts,{writeFlash:async({fileArray:[f]})=>mem.set(f.data,f.address)},read,()=>{})
function fake(t,n=3){
 const b=new Uint8Array(131072).fill(255),v=new DataView(b.buffer),s=b.subarray(4096,36864),p=s.subarray(0x2f2c)
 s.fill(0);p[0]=n;p[n+1]=255
 for(let i=0;i<n;i++){
  p[i+1]=p[8+i*44]=i+1;p[9+i*44]=1;p[41+i*44]=10+i
  p[272+i*11]=80+i;p[338+i*11]=90+i
 }
 s[0x3523]=255-(s.slice(0x2598,0x3523).reduce((a,b)=>a+b,0)&255)
 ;[0x31564247,t.crc,3,crc32(s)].forEach((x,i)=>v.setUint32(i*4,x,true))
 v.setUint32(16,crc32(b.slice(0,16)),true)
 return b
}
for(const t of titles){
 for(let n=1;n<=6;n++)for(let i=0;i<n;i++){
  const b=bankInfo(fake(t,n))
  if(n===1){assert.throws(()=>moveMember(b,i));continue}
  const {next,member}=moveMember(b,i),m=new Uint8Array(await member.arrayBuffer())
  assert.equal(m.length,69);assert.equal(m[47],80+i);assert.equal(m[58],90+i)
  const after=bankInfo(next)
  assert.equal(after.latest[4096+0x2f2c],n-1)
  for(let j=0;j<n-1;j++)assert.deepEqual(await exportMember(after,j).arrayBuffer(),await exportMember(b,j+(j>=i)).arrayBuffer())
 }
 const b=fake(t),file=await gameFile(b,'board')
 assert.deepEqual(await readGameFile(file,'board',t),b)
 await assert.rejects(readGameFile(file,'other',t))
 await assert.rejects(readGameFile(file,'board',titles.find(x=>x!==t)))
 b[5000]^=1;assert.throws(()=>bankInfo(b))
}
mem.set(fs.readFileSync('../dist/telenda_field.bin'),app)
const backup=await snapshot(read,'board',true)
await assert.rejects(unpack(backup,'other'))
await assert.rejects(packGame(new Blob([new Uint8Array(1048576)])))
for(const f of process.argv.slice(2)){
 const r=await packGame(new Blob([fs.readFileSync(f)]))
 const gp=await gamePlan(read,r,null,'board')
 if(gp.old&&gp.old.bank===r.title.bank&&gp.old!==r.title)assert.ok(gp.replaced)
 await write(gp.parts)
 assert.equal(await identifyGame(await read(...gameRanges[0])),r.title)
 const addr=gameRanges[r.title.bank][0],raw=fake(r.title)
 mem.set(raw,addr)
 const save=await gameFile(raw,'board')
 mem.set(fake(r.title,2),addr)
 const restore=await gamePlan(read,null,save,'board')
 assert.ok(restore.replaced);await write(restore.parts);assert.deepEqual(await read(addr,raw.length),raw)
 r.slot[99]^=1;await assert.rejects(identifyGame(r.slot))
 console.log(r.title.name,'pack, switch, restore, corruption passed')
}
await write(await unpack(backup,'board'))
for(const r of gameRanges)assert.ok((await read(...r)).every(x=>x===255))
mem.fill(255);mem.set(new TextEncoder().encode('muse-gadget\0'),art+80)
assert.equal((await unpack(await snapshot(read,'board',false),'board')).length,8)
console.log('PASS party moves, last member, backup binding, restore, factory')
const linked=fake(titles[0])
const v=new DataView(linked.buffer),set=(a,x)=>v.setUint32(a,x,true)
set(32,0x33444e45);set(128,0x314b4e4c);set(132,3);set(136,4)
linked[153]=1;set(496,crc32(linked.slice(128,496)))
assert.throws(()=>bankInfo(linked),/visitor/)
linked[153]=0;set(496,crc32(linked.slice(128,496)))
assert.equal(bankInfo(moveMember(bankInfo(linked),1).next).tx,4)
set(32,0xffffffff);assert.throws(()=>bankInfo(linked),/Unfinished/)
const faint=fake(titles[0],2)
faint[4096+0x2f2c+9]=0;faint[4096+0x3523]++
const dv=new DataView(faint.buffer)
dv.setUint32(12,crc32(faint.slice(4096,36864)),true)
dv.setUint32(16,crc32(faint.slice(0,16)),true)
assert.throws(()=>moveMember(bankInfo(faint),1),/healthy/)
console.log('PASS visitor, transaction, interrupted transfer and fainted party guards')
