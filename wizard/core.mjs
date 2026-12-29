const check=(ok,msg)=>{if(!ok)throw Error(msg)}
const sha=async a=>Array.from(new Uint8Array(await crypto.subtle.digest('SHA-256',a)),b=>b.toString(16).padStart(2,'0')).join('')
const same=(a,b)=>a.length===b.length&&a.every((v,i)=>v===b[i])
const text=a=>new TextDecoder().decode(a)
const app=0x420000,art=0x20000,archive=0x830000,speech=0xd00000,select=0x1e000
const library=0x377000,saves=0xbb0000,saveSize=0x80000
const upgradeRanges=[[app,0x400000],[library,app-library],[saves,saveSize]]
const regions=[[app,0x400000],[archive,0x380000],[speech,0x300000],[select,4096],[art,0x400000]]
const boot='c69672e510a27680029c54665ac088dbf6abb24080685f026233c533e6c41293'
const prior='deaa9cb16bf058ed8c0e214464b8c670c06a306bcebefd759392a29acd23294f'
async function previous(data){
 if(await sha(data.subarray(0,4036816))==='b81973cb0ad59b50af2660332d0144be0e0c1739860e771ee8924d268a071a6e')return true
 if(await sha(data.subarray(0,4034528))==='3c6699aab51965ba6172410d9750a0f181db7c141982de32b238e52d9aa1159e')return true
 if(await sha(data.subarray(0,4034032))==='c784af7ec3fa1c24af3331cd8d1f0fd83e5d42fc5ab6e50a3e36e9a94ad4de4d')return true
 if(await sha(data.subarray(0,3969328))==='153ea9bf3af96d80db9c26f0675ba5e0020c672a29b900e75c7185ce23668687')return true
 if(await sha(data.subarray(0,4030848))==='4da8977eccb190d99890df2c841b1b4deaf8ce4673703771b3193af1ac46f9bd')return true
 if(await sha(data.subarray(0,3955312))==='f77c0861f600c161d0757d8ccfb58f30b8b391cf62f2e3e6de3de8e0bed2f397')return true
 return await sha(data.subarray(0,4168768))==='9a9faffd7e85914aaae3f60944f4baae599331e97082a48a2edd861b21f0715c'||await sha(data.subarray(0,4149888))===prior||await sha(data.subarray(0,4161344))==='cfbc27df43700441861446ec708b01794b737c0c8ff6444df5bb50db13059120'||await sha(data.subarray(0,4164224))==='5c2db97f085b3eea7b736d094bbafa74e1024c1d5a1858e0f6c49ddaae286a6f'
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
  const pack=new Uint8Array(0x400000).fill(255);pack.set(files.art);pack.set(files.team,library-art)
  return [[archive,files.archive],[speech,files.speech],[app,files.app],[select,files.second],[art,pack]]
 }
 check(same(second,files.second),'Unknown boot selection')
 for(const [addr,file] of [[art,files.art],[archive,files.archive],[speech,files.speech]])
  check(same(await read(addr,file.length),file),'Different asset or voice release')
 const installed=await read(app,0x400000)
 const current=same(installed.subarray(0,files.app.length),files.app)
 check(current||await previous(installed),'Unrecognized Field Dex version')
 const tail=await read(library,app-library)
 const ready=same(tail.subarray(0,files.team.length),files.team)&&blank(tail.subarray(files.team.length))
 check(ready||(!current&&blank(tail)),'Unexpected team library. Use the original recovery file.')
 return current?[]:[...ready?[]:[[library,files.team]],[app,files.app]]
}
async function snapshot(read,key,update){
 const ranges=(update?upgradeRanges:regions).concat(gameRanges)
 const pieces=[]
 for(const [addr,len] of ranges)pieces.push(await read(addr,len))
 const payload=new Uint8Array(await new Blob(pieces).arrayBuffer())
 const header=new TextEncoder().encode(JSON.stringify({format:update?'FieldDex3':'FieldDex4',key,update,hash:await sha(payload)}).padEnd(512))
 return new Blob([header,payload])
}
async function unpack(blob,key){
 const h=JSON.parse(text(await blob.slice(0,512).arrayBuffer()))
 const full=h.format===(h.update?'FieldDex3':'FieldDex4')
 check((full||h.format==='FieldDex1'||(h.update&&h.format==='FieldDex2'))&&h.key===key&&typeof h.update==='boolean','Wrong device or backup version')
 const ranges=full?(h.update?upgradeRanges:regions).concat(gameRanges):h.update?(h.format==='FieldDex2'?upgradeRanges:regions.slice(0,1)):regions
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
  const r=regions.concat(upgradeRanges,gameRanges).find(v=>v[0]===address)
  check(r&&data.length>0&&data.length<=r[1],'Out of bounds')
  const title='Writing '+({[cartridge]:'cartridge',[0xcb0000]:'Red / Blue save',[0xcd0000]:'Yellow save',[library]:'team library',[saves]:'trainer saves',[app]:'Field app',[art]:'first slot',[archive]:'Dex data',[speech]:'speech model',[select]:'boot selection'})[address]
  show(title,0)
  await loader.writeFlash({fileArray:[{address,data}],flashSize:'16MB',flashFreq:'keep',flashMode:'keep',eraseAll:false,compress:true,reportProgress:(_,n,total)=>show(title,n/total)})
  check(same(await read(address,data.length),data),'Write verification failed. Use Restore.')
 }
}
// Save wire format mirrors journal.h, colony_store.h and profile_store.h.
// Only the latest committed generation goes into a portable trainer file.
const u32=(a,o)=>new DataView(a.buffer,a.byteOffset,a.length).getUint32(o,true)
function crc32(a){
 let x=-1
 for(const b of a){x^=b;for(let i=0;i<8;i++)x=(x>>>1)^((x&1)?0xedb88320:0)}
 return (~x)>>>0
}
function trainer(raw){
 check(raw.length===saveSize,'Wrong save length')
 let j,at
 for(let i=0x70000;i<saveSize;i+=512){
  const b=raw.subarray(i,i+512)
  if(u32(b,508)!==0x454e4421)continue
  check(u32(b,0)===0x544c4201&&crc32(b.subarray(0,456))===u32(b,456),'Damaged journal')
  if(!j||((u32(b,4)-u32(j,4))|0)>0){j=b;at=i}
 }
 check(j&&j[502]===71&&j[503]===3&&j[496]===80&&crc32(j.subarray(0,504))===u32(j,504),'Open Field Dex and save before transfer')
 const c=u32(j,472)*32768,p=(j[497]&127)*32768
 check(c<11*32768&&p>=11*32768&&p<14*32768,'Invalid slot')
 for(const i of [c,p])check(u32(raw,i)===0x33444c46&&u32(raw,i+4)===30864,'Wrong save layout')
 const crc=(i,n)=>crc32(raw.subarray(i,i+n))
 check(crc(c+16,30864)===u32(j,476)&&u32(j,476)===u32(raw,c+8),'Damaged collection')
 check((!u32(raw,c+16)&&!u32(raw,c+20))||(raw[c+90]&1),'Return your Field Walk traveler first')
 const v=raw[p+23]
 check(v===1||v===2,'Unsupported profile')
 const sums=new Uint8Array(v===2?12:8),view=new DataView(sums.buffer)
 view.setUint32(0,crc(p+16,10576),true);view.setUint32(4,crc(p+10592,304),true)
 if(v===2)view.setUint32(8,crc(p+12288,13824),true)
 const fish=j[497]&128
 check(crc32(sums)===u32(raw,p+8)&&((crc32(sums)^(fish?crc(c+30880,1728):0))>>>0)===u32(j,498),'Damaged profile or catches')
 check(crc(p+10896,212)===u32(raw,p+11108)&&u32(raw,p+11112)===0x3247454c&&crc(p+11116,244)===u32(raw,p+11360),'Damaged bookmarks or league')
 const clean=new Uint8Array(saveSize).fill(255)
 clean.set(j,at)
 clean.set(raw.subarray(c,c+30880+(fish?1728:0)),c)
 clean.set(raw.subarray(p,p+11364),p)
 if(v===2)clean.set(raw.subarray(p+12288,p+26112),p+12288)
 return clean
}
async function saveFile(raw,device=null){
 const data=device?raw:trainer(raw)
 const head={format:'Trainer1',device,hash:await sha(data)}
 return new Blob([new TextEncoder().encode(JSON.stringify(head).padEnd(512)),data])
}
async function loadFile(file,device=null){
 check(file.size===512+saveSize,'Wrong trainer file size')
 const h=JSON.parse(text(await file.slice(0,512).arrayBuffer()))
 const data=new Uint8Array(await file.slice(512).arrayBuffer())
 check(h.format==='Trainer1'&&h.device===device&&h.hash===await sha(data),'Wrong device, file type or damaged trainer')
 if(!device)check(same(data,trainer(data)),'Unexpected save history')
 return data
}
