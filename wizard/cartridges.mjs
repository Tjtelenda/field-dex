// No network requests. All selected files stay in this browser process.
const cartridge=0xc30000, cartLength=0x80000, bankLength=0x20000
const gameRanges=[[cartridge,cartLength],[0xcb0000,bankLength],[0xcd0000,bankLength]]
const titles=[
 {name:'Red',crc:0x9f7fdd53,hash:'5ca7ba01642a3b27b0cc0b5349b52792795b62d3ed977e98a09390659af96b7b',bank:1,offset:28},
 {name:'Blue',crc:0xd6da8a1a,hash:'2a951313c2640e8c2cb21f25d1db019ae6245d9c7121f754fa61afd7bee6452d',bank:1,offset:0},
 {name:'Yellow',crc:0x7d527d62,hash:'8cbaa499397e4f1a679c992ea9382a2dd7942ab398b48c19829c2d9529de47bf',bank:2,offset:24}
]
async function processCart(data,decode){
 const stream=new Blob([data]).stream().pipeThrough(decode?new DecompressionStream('deflate-raw'):new CompressionStream('deflate-raw'))
 const result=new Uint8Array(decode?1048576:cartLength-16)
 let pos=0
 for await(const piece of stream){
  check(pos+piece.length<=result.length,'Game does not fit the reserved slot')
  result.set(piece,pos);pos+=piece.length
 }
 return result.slice(0,pos)
}
async function identifyGame(slot){
 check(slot.length===cartLength,'Short game slot')
 if(blank(slot))return null
 const title=titles.find(t=>t.crc===u32(slot,4)),n=u32(slot,8)
 check(title&&u32(slot,0)===0x31424754&&n&&n<=cartLength-16&&blank(slot.subarray(16+n)),'Unknown cartridge or occupied storage')
 const body=slot.subarray(16,16+n)
 check(crc32(body)===u32(slot,12)&&await sha(await processCart(body,true))===title.hash,'Cartridge verification failed')
 return title
}
async function packGame(file){
 check(file.size===1048576,'Choose an unmodified English 1 MiB .gb file')
 const raw=new Uint8Array(await file.arrayBuffer()),hash=await sha(raw)
 const title=titles.find(t=>t.hash===hash)
 check(title,'Supported English Red, Blue or Yellow file required')
 const data=await processCart(raw,false),slot=new Uint8Array(cartLength).fill(255),v=new DataView(slot.buffer)
 ;[0x31424754,title.crc,data.length,crc32(data)].forEach((word,i)=>v.setUint32(4*i,word,true))
 slot.set(data,16);check(await identifyGame(slot)===title,'Game failed round trip')
 return {slot,title}
}
function links(raw){
 if(blank(raw))return new Uint8Array(32)
 const safe=trainer(raw)
 for(let i=0x70000;i<saveSize;i+=512)if(u32(safe,i+508)===0x454e4421){
  const p=(safe[i+497]&127)*32768
  if(safe[p+23]!==2)return new Uint8Array(32)
  const w=safe.slice(p+24484,p+24516)
  check(!(w[20]||w[21]||w[22]),'Return all visiting partners to the game first')
  return w
 }
 throw Error('Could not check Partner Station')
}
function bankInfo(raw){
 check(raw.length===bankLength,'Wrong game save length')
 let title,seq,tx,latest
 for(const o of [0,65536]){
  const b=raw.subarray(o,o+65536)
  if(blank(b))continue
  const edition=titles.find(t=>t.crc===u32(b,4))
  check(edition&&(!title||title===edition)&&u32(b,0)===0x31564247&&u32(b,16)===crc32(b.subarray(0,16))&&u32(b,12)===crc32(b.subarray(4096,36864)),'Unrecognized game save. Keep the original device intact.')
  title=edition
  if(seq===undefined||((u32(b,8)-seq)|0)>0){
   seq=u32(b,8);latest=b
  }
 }
 if(latest){
   const b=latest
   if(blank(b.subarray(128,500)))tx=0
   else{
    check(u32(b,128)===0x314b4e4c&&u32(b,132)===seq&&u32(b,32)===0x33444e45&&u32(b,496)===crc32(b.subarray(128,496)),'Unfinished transfer. Return to the original game.')
    check(!b[153],'Bring every visitor back first')
    tx=u32(b,136)
   }
 }
 return {title,latest,tx:tx||0}
}
async function gameFile(raw,key){
 const {title,tx}=bankInfo(raw)
 check(title,'Start and save a game first')
 return new Blob([new TextEncoder().encode(JSON.stringify({format:'Victory1',key,game:title.name,tx,hash:await sha(raw)}).padEnd(512)),raw])
}
async function readGameFile(file,key,title){
 check(file.size===512+bankLength,'Choose a .fdxgame backup')
 const h=JSON.parse(text(await file.slice(0,512).arrayBuffer()))
 const data=new Uint8Array(await file.slice(512).arrayBuffer()),meta=bankInfo(data)
 check(h.format==='Victory1'&&h.key===key&&h.game===title.name&&meta.title===title&&meta.tx===h.tx&&h.hash===await sha(data),'Wrong game, different device or damaged game save')
 return data
}
async function gamePlan(read,rom,file,key){
 const oldSlot=await read(cartridge,cartLength),old=await identifyGame(oldSlot)
 const title=rom?.title||old
 check(title,'Choose a .gb game first')
 const wallet=links(await read(saves,saveSize))
 const parts=[],addr=gameRanges[title.bank][0],raw=await read(addr,bankLength)
 const prior=bankInfo(raw)
 check(!prior.title||prior.title.bank===title.bank,'Unexpected save area')
 const next=file?await readGameFile(file,key,title):prior.title===title?raw:new Uint8Array(bankLength).fill(255)
 check(u32(wallet,title.offset)===bankInfo(next).tx,'Choose the matching game backup from your last Partner Station visit')
 if(old!==title)parts.push([cartridge,rom.slot])
 if(!same(next,raw))parts.push([addr,next])
 return {parts,title,old,replaced:!blank(raw)&&!same(next,raw)?raw:null}
}
function unlinked(raw){
 const w=links(raw)
 check(titles.every(t=>!u32(w,t.offset)),'Partner Station progress requires a paired recovery backup. Trainer-only moves are disabled.')
 return raw
}
function exportMember(bank,slot){
 const s=bank.latest.subarray(4096,36864),p=s.subarray(0x2f2c)
 check((s.subarray(0x2598,0x3524).reduce((a,b)=>a+b,0)&255)===255,'Use Save in the original game first')
 check(p[0]>=1&&p[0]<=6&&p[p[0]+1]===255&&Number.isInteger(slot)&&slot>=0&&slot<p[0],'Choose an occupied party slot')
 const mon=p.slice(8+44*slot,52+44*slot)
 check(mon[0]&&mon[0]<=190&&mon[0]===p[1+slot]&&mon[33]>=1&&mon[33]<=100,'Invalid party member')
 const at=272+11*slot
 return new Blob([Uint8Array.of(1,mon[0],255),mon,p.slice(at,at+11),p.slice(at+66,at+77)])
}
function moveMember(bank,slot){
 const member=exportMember(bank,slot)
 const next=new Uint8Array(bankLength).fill(255)
 next.set(bank.latest.subarray(0,36864))
 next.fill(255,64,128)
 const s=next.subarray(4096,36864),p=s.subarray(0x2f2c),n=p[0]
 let healthy=false
 for(let i=0;i<n;i++){
  exportMember(bank,i)
  if(i!==slot&&(p[9+i*44]||p[10+i*44]))healthy=true
 }
 check(healthy,'Keep at least one healthy party member')
 for(const [base,size] of [[1,1],[8,44],[272,11],[338,11]]){
  p.copyWithin(base+slot*size,base+(slot+1)*size,base+n*size)
  p.fill(size===1?255:size===11?80:0,base+(n-1)*size,base+n*size)
 }
 p[0]--
 s[0x3523]=255-(s.subarray(0x2598,0x3523).reduce((a,b)=>a+b,0)&255)
 const v=new DataView(next.buffer)
 v.setUint32(12,crc32(s),true);v.setUint32(16,crc32(next.subarray(0,16)),true)
 exportMember(bankInfo(next),0)
 return {next,member,level:bank.latest[4096+0x2f2c+41+slot*44]}
}
