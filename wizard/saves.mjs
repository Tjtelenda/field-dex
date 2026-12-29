// Run favorites_test first to generate synthetic fixtures in private/.
import fs from 'node:fs'
import assert from 'node:assert/strict'
const code=fs.readFileSync('core.mjs','utf8')+fs.readFileSync('cartridges.mjs','utf8')+'\nexport {trainer,loadFile,saveFile,apply,sha};'
const {trainer,loadFile,saveFile,apply,sha}=await import('data:text/javascript;base64,'+Buffer.from(code).toString('base64'))
const key='test-only'
const current=new Uint8Array(16777216).fill(255)
const mem=new Uint8Array(16777216).fill(255)
const read=async(a,n)=>mem.slice(a,a+n)
const loader={chip:{CHIP_NAME:'ESP32-S3',getChipFeatures:async()=>['Embedded PSRAM 8MB'],readMac:async()=>'dummy'},detectFlashSize:async()=>'16MB',getSecurityInfo:async()=>({flags:0,flashCryptCnt:0}),writeFlash:async({fileArray:[{address,data}],eraseAll})=>{assert.equal(eraseAll,false);mem.fill(255,address,address+Math.ceil(data.length/4096)*4096);mem.set(data,address)}}
const raw=new Uint8Array(fs.readFileSync('../private/trainer-fixture.bin'))
const away=new Uint8Array(fs.readFileSync('../private/away-fixture.bin'))
assert.throws(()=>trainer(away),/traveler/)
const portable=await saveFile(raw),undo=await saveFile(raw,key)
await assert.rejects(loadFile(undo,'elsewhere'))
await assert.rejects(loadFile(undo))
await assert.rejects(loadFile(portable,key))
await assert.rejects(loadFile(new Blob([portable.slice(0,-1),'X'])))
const clean=await loadFile(portable)
fs.writeFileSync('../private/imported.bin',clean)
assert.deepEqual(trainer(clean),clean)
for(let i=0;i<clean.length;i+=32768){
 let pos=i
 while(pos<i+32768&&clean[pos]===255)pos++
 if(pos===i+32768)continue
 const corrupt=clean.slice();corrupt[pos+40]^=1
 assert.throws(()=>trainer(corrupt))
}
mem.set(current);mem.set(raw,0xbb0000)
const oldState=await sha(mem)
await apply([[0xbb0000,clean]],loader,read,()=>{})
await apply([[0xbb0000,await loadFile(undo,key)]],loader,read,()=>{})
assert.equal(await sha(mem),oldState)
console.log('PASS portable trainer, active walk refusal, CRC failures, wrong device, exact undo')
