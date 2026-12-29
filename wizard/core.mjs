const check=(ok,msg)=>{if(!ok)throw Error(msg)}
const sha=async a=>Array.from(new Uint8Array(await crypto.subtle.digest('SHA-256',a)),b=>b.toString(16).padStart(2,'0')).join('')
const same=(a,b)=>a.length===b.length&&a.every((v,i)=>v===b[i])
const text=a=>new TextDecoder().decode(a)
const app=0x420000,art=0x20000,archive=0x830000,speech=0xd00000,select=0x1e000
const regions=[[app,0x400000],[archive,0x380000],[speech,0x300000],[select,4096],[art,0x400000]]
const boot='c69672e510a27680029c54665ac088dbf6abb24080685f026233c533e6c41293'
const prior='deaa9cb16bf058ed8c0e214464b8c670c06a306bcebefd759392a29acd23294f'
async function previous(data){
 return await sha(data.subarray(0,4149888))===prior||await sha(data.subarray(0,4161344))==='cfbc27df43700441861446ec708b01794b737c0c8ff6444df5bb50db13059120'||await sha(data.subarray(0,4164224))==='5c2db97f085b3eea7b736d094bbafa74e1024c1d5a1858e0f6c49ddaae286a6f'
||await sha(data.subarray(0,4163568))==='559a024fd99a35754790a7ee28feac951bc1409b2504118d01cb372b4678e0d6'
||await sha(data.subarray(0,4163904))==='f50f3bf59a2bcf8faa6023c90ada1ff4a859346f63362dd6df2e5518743c44dd'
||await sha(data.subarray(0,4168208))==='36735ef85679b264c008c62b09dfb17406ae82b6baf2f57b768635862e30e9c1'
||await sha(data.subarray(0,4168608))==='e9bdd65766a3f1d9edb362c6d53e4fa8058d6cb13a30be4852424222d057b71c'
}
const blank=a=>a.every(v=>v===255)
async function checkBoard(loader,files,read){
 check(loader.chip.CHIP_NAME==='ESP32-S3'&&!loader.secureDownloadMode,'Unsupported chip or restricted download mode')
 const sec=await loader.getSecurityInfo()
 check(sec.flags===0&&sec.flashCryptCnt===0,'Protected or unfamiliar security settings')
 check(await loader.detectFlashSize()==='16MB'&&(await loader.chip.getChipFeatures(loader)).join().includes('Embedded PSRAM 8MB'),'Expected 16 MB flash and 8 MB embedded PSRAM')
 check(await sha(await read(0,32768))===boot&&same(await read(0x10000,3072),files.table),'Unrecognized bootloader or partition layout')
 check(same(await read(0x1d000,4096),files.first),'Unrecognized first boot record')
 return sha(new TextEncoder().encode(await loader.chip.readMac(loader)))
}
async function plan(files,read){
 const second=await read(select,4096)
 if(blank(second)){
  const head=await read(art,4096)
  check(head[0]===233&&head[12]===9&&text(head.slice(80,92))==='muse-gadget\0','Expected original Muse app')
  for(const [addr,len] of regions.slice(0,3))check(blank(await read(addr,len)),'Reserved space in use. No install.')
  check(blank(await read(0xbb0000,0x80000)),'Existing saves detected')
  const pack=new Uint8Array(0x400000).fill(255);pack.set(files.art)
  return [[archive,files.archive],[speech,files.speech],[app,files.app],[select,files.second],[art,pack]]
 }
 check(same(second,files.second),'Unknown boot selection')
 for(const [addr,file] of [[art,files.art],[archive,files.archive],[speech,files.speech]])
  check(same(await read(addr,file.length),file),'Different asset or voice release')
 const installed=await read(app,0x400000)
 if(same(installed.subarray(0,files.app.length),files.app))return []
 check(await previous(installed),'Unrecognized Field Dex version')
 return [[app,files.app]]
}
async function snapshot(read,key,update){
 const ranges=update?regions.slice(0,1):regions
 const pieces=[]
 for(const [addr,len] of ranges)pieces.push(await read(addr,len))
 const payload=new Uint8Array(await new Blob(pieces).arrayBuffer())
 const header=new TextEncoder().encode(JSON.stringify({format:'FieldDex1',key,update,hash:await sha(payload)}).padEnd(512))
 return new Blob([header,payload])
}
async function unpack(blob,key){
 const h=JSON.parse(text(await blob.slice(0,512).arrayBuffer()))
 check(h.format==='FieldDex1'&&h.key===key&&typeof h.update==='boolean','Wrong device or backup version')
 const ranges=h.update?regions.slice(0,1):regions
 check(blob.size===512+ranges.reduce((n,r)=>n+r[1],0),'Wrong backup length')
 const data=new Uint8Array(await blob.slice(512).arrayBuffer())
 check(h.hash===await sha(data),'Damaged recovery file')
 let offset=0
 const parts=ranges.map(([addr,n])=>[addr,data.subarray(offset,(offset+=n))])
 if(h.update)check(await previous(parts[0][1]),'Invalid previous app')
 else check(blank(parts[3][1])&&text(parts[4][1].slice(80,92))==='muse-gadget\0'&&parts.slice(0,3).every(p=>blank(p[1])),'Invalid factory backup')
 return parts.reverse()
}
async function apply(parts,loader,read,show){
 for(const [address,data] of parts){
  const r=regions.find(v=>v[0]===address)
  check(r&&data.length>0&&data.length<=r[1],'Out of bounds')
  const title='Writing '+({[app]:'Field app',[art]:'first slot',[archive]:'Dex data',[speech]:'speech model',[select]:'boot selection'})[address]
  show(title,0)
  await loader.writeFlash({fileArray:[{address,data}],flashSize:'16MB',flashFreq:'keep',flashMode:'keep',eraseAll:false,compress:true,reportProgress:(_,n,total)=>show(title,n/total)})
  check(same(await read(address,data.length),data),'Write verification failed. Use Restore.')
 }
}
