const el=id=>document.getElementById(id)
const show=(s,f=0)=>{el('status').textContent=s;el('bar').value=f}
const files={}
let loader,port,transport,key,parts,recovery,busy=false,modified=false
function buttons(...ids){for(const b of document.querySelectorAll('button'))b.hidden=!ids.includes(b.id)}
async function read(addr,n){
 const data=new Uint8Array(n)
 for(let i=0;i<n;i+=0x20000){
  show('Reading and checking 0x'+addr.toString(16).toUpperCase(),i/n)
  const count=Math.min(n-i,0x20000),chunk=await loader.readFlash(addr+i,count)
  check(chunk.length===count,'Short read')
  data.set(chunk,i)
 }
 return data
}
async function close(reset){
 try{if(reset&&loader)await loader.after('hard_reset')}finally{if(transport)await transport.disconnect()}
}
function bind(id,fn){el(id).onclick=async()=>{
 if(busy)return
 busy=true;buttons()
 try{await fn()}catch(e){
  try{await close(false)}catch{}
  show((modified?'Interrupted. Keep your backup and reopen Restore. ':'No flash writes. Reconnect USB and reload to retry. ')+e.message)
  buttons('reload')
 }finally{busy=false}
}}
let displaced,member,memberHandle,summary=''
async function connect(restore){
 port=await navigator.serial.requestPort({filters:[{usbVendorId:0x303a,usbProductId:0x1001}]})
 show('Checking USB and memory')
 transport=new Transport(port,false)
 loader=new ESPLoader({transport,baudrate:115200,terminal:{clean(){},write(){},writeLine(){}}})
 await loader.main()
 key=await checkBoard(loader,files,read)
 if(restore==="trainer"){await manage();return}
 if(restore===true){
  parts=await unpack(recovery,key)
  show('Same device and backup verified. Restore replaces the saved flash regions, including any newer training in the first slot for a factory restore.')
  buttons('commit','cancel');el('commit').textContent='Restore this device';return
 }
 parts=await plan(files,read)
 const fresh=parts[0]?.[0]===archive
 const game=el('rom').files[0],file=el('gamefile').files[0]
 if(restore===false){
  check(!file,'Use Change game for a game save')
  if(fresh){
   check(game,'Select one ROM for initial setup')
   for(const [addr,len] of gameRanges)check(blank(await read(addr,len)),'Game space occupied')
  }else check(!game,'For an existing device, clear the ROM selection and update first, then use Change game')
  if(game){
   const rom=await packGame(game)
   parts.push([cartridge,rom.slot]);summary='Replace Muse with Field Dex and '+rom.title.name
  }else summary='Update Field Dex and preserve your games'
 }else{
  check(!parts.length,'Update Field Dex first')
  if(restore==='swap'){
   check(game||file,'Choose a game or a matching save')
   const gp=await gamePlan(read,game?await packGame(game):null,file,key)
   parts=gp.parts
   summary='Switch to '+gp.title.name+(file?' with the selected save':'')
   if(gp.replaced)displaced=await gameFile(gp.replaced,key)
  }else{
   const title=await identifyGame(await read(cartridge,cartLength))
   check(title,'No game installed')
   const addr=gameRanges[title.bank][0],raw=await read(addr,bankLength),bank=bankInfo(raw)
   check(bank.title===title&&bank.tx===u32(links(await read(saves,saveSize)),title.offset),'Save in game and return visitors first')
   if(restore==='exportGame'){
    incoming=await gameFile(raw,key);await close(true);show('Save '+title.name+' locally');buttons('localGame');return
   }
   const slot=Number(el('slot').value)-1
   const out=moveMember(bank,slot)
   const cart=await read(cartridge,cartLength),rom=await processCart(cart.slice(16,16+u32(cart,8)),true)
   const id=rom[(title.name==='Yellow'?0x410b0:266275)+bank.latest[4096+0x2f2d+slot]]
   check(id>0&&id<=151,'Unrecognized party member')
   member=out.member;parts=[[addr,out.next]]
   summary='Remove #'+id+' Lv '+out.level+' from '+title.name+' slot '+(slot+1)+' and clear quick resume'
  }
 }
 if(!parts.length){await close(true);show('Already current. No changes needed.',1);buttons('reload');return}
 show(summary+'. Save '+(displaced?'the outgoing game and then ':'')+'a private recovery file first.')
 buttons(displaced?'displace':'backup','cancel')
}
for(const id of ['swap','exportGame','move'])bind(id,()=>connect(id))
bind('localGame',async()=>{await writeLocal(incoming,'.fdxgame');show('Game backup verified',1);buttons('reload')})
bind('displace',async()=>{await writeLocal(displaced,'.fdxgame');show('Outgoing save verified. '+summary);buttons('backup','cancel')})
let action,incoming
async function writeLocal(blob,suffix){
 const h=await window.showSaveFilePicker({suggestedName:'Field-Dex-'+Date.now()+suffix})
 check((await h.getFile()).size===0,'Choose a new file')
 const w=await h.createWritable();await w.write(blob);await w.close()
 check(await sha(await (await h.getFile()).arrayBuffer())===await sha(await blob.arrayBuffer()),'Local file readback failed')
}
async function manage(){
 check((await plan(files,read)).length===0,'Update Field Dex before managing saves')
 unlinked(await read(saves,saveSize))
 if(action==='undo'){
  parts=[[saves,unlinked(await loadFile(incoming,key))]]
  show('Restore your private save backup on this device? All newer trainer progress will be lost.')
 }else{
  const raw=await read(saves,saveSize)
  if(action==='exporter'){
   const blob=await saveFile(raw)
   await close(true);incoming=blob;show('Trainer checked. Choose a new local file.');buttons('saveAs');return
  }
  if(!blank(raw))trainer(raw)
  parts=[[saves,unlinked(await loadFile(incoming))]]
  incoming=await saveFile(raw,key)
  show('Before replacing this trainer, save an undo file for this device. Voice training stays here.')
  buttons('undoAs','cancel');return
 }
 buttons('commit','cancel');el('commit').textContent='Restore saved trainer'
}
bind('saveAs',async()=>{await writeLocal(incoming,'.fdxs');show('Trainer saved and verified. Keep it private.',1);buttons('reload')})
bind('undoAs',async()=>{
 await writeLocal(incoming,'.fdxu')
 show('Undo file verified. Replace all current progress with the selected trainer? Only use your own files.')
 buttons('commit','cancel');el('commit').textContent='Replace trainer'
})
bind('exporter',()=>{action='exporter';return connect('trainer')})
for(const id of ['importer','undo'])bind(id,async()=>{
 action=id
 const [h]=await window.showOpenFilePicker({multiple:false});incoming=await h.getFile()
 if(id==='importer')await loadFile(incoming)
 show('Connect your AIPI Lite for verification.');buttons('target','reload')
})
bind('target',()=>connect('trainer'))
bind('connect',()=>connect(false))
bind('restore',async()=>{
 const [handle]=await window.showOpenFilePicker({multiple:false})
 recovery=await handle.getFile()
 show('Connect the original AIPI to check this backup. Only use your own recovery file.')
 buttons('recover','reload')
})
bind('recover',()=>connect(true))
bind('backup',async()=>{
 const handle=await window.showSaveFilePicker({suggestedName:'AIPI-recovery-'+Date.now()+'.fdx'})
 check((await handle.getFile()).size===0,'Choose a new empty backup file')
 const blob=await snapshot(read,key,parts[0][0]!==archive)
 const out=await handle.createWritable();await out.write(blob);await out.close()
 const file=await handle.getFile()
 check(await sha(await file.arrayBuffer())===await sha(await blob.arrayBuffer()),'Backup readback mismatch')
 await unpack(file,key)
 el('commit').textContent=summary
 show('Recovery file verified. Keep the cable connected and the computer awake until all checks finish.')
 buttons('commit','cancel')
})
bind('commit',async()=>{
 if(member){
  memberHandle=await window.showSaveFilePicker({suggestedName:'Party-'+Date.now()+'.pk1'})
  check((await memberHandle.getFile()).size===0,'Choose an empty file')
 }
 check(key===await checkBoard(loader,files,read),'Device changed')
 modified=true
 await apply(parts,loader,read,show)
 if(member){
  const w=await memberHandle.createWritable();await w.write(member);await w.close()
  check(await sha(await (await memberHandle.getFile()).arrayBuffer())===await sha(await member.arrayBuffer()),'Export failed. Recover with Restore.')
  await close(true);show('Party removal and .pk1 file verified. Export only.',1);buttons('reload');return
 }
 await close(true)
 show(action?'Trainer write verified. Check your profile on the AIPI.':recovery?'Restore verified. Check the device screen.':'Flash verified. Check startup on the device. A fresh install begins with the professor.',1)
 buttons('reload')
})
bind('cancel',async()=>{await close(true);show('Cancelled. No changes made.');buttons('reload')})
el('reload').onclick=()=>location.reload()
window.onbeforeunload=e=>{if(busy&&modified){e.preventDefault();e.returnValue=true}}
async function start(){
 buttons()
 check(navigator.serial&&window.showSaveFilePicker&&window.showOpenFilePicker&&crypto.subtle,'Open this extracted file in current desktop Chrome or Edge with serial and local file access.')
 for(const [name,[digest,b64]] of Object.entries(payload)){
  const data=Uint8Array.from(atob(b64),ch=>ch.charCodeAt(0))
  check(await sha(data)===digest,'File damaged. Download again.')
  files[name]=data
 }
 show('Ready. Connect one AIPI Lite with a USB data cable.',1)
 buttons('connect','swap','exportGame','move','restore','exporter','importer','undo')
}
start().catch(e=>show(e.message))
