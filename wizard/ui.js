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
async function connect(restore){
 port=await navigator.serial.requestPort({filters:[{usbVendorId:0x303a,usbProductId:0x1001}]})
 show('Checking USB and memory')
 transport=new Transport(port,false)
 loader=new ESPLoader({transport,baudrate:115200,terminal:{clean(){},write(){},writeLine(){}}})
 await loader.main()
 key=await checkBoard(loader,files,read)
 if(restore){
  parts=await unpack(recovery,key)
  show('Same device and backup verified. Restore replaces the saved flash regions, including any newer training in the first slot for a factory restore.')
  buttons('commit','cancel');el('commit').textContent='Restore this device';return
 }
 parts=await plan(files,read)
 if(!parts.length){await close(true);show('Already current. No changes needed.',1);buttons('reload');return}
 show(parts.length===1?'Previous Field Dex detected. Update the app only. Your collection and trained voices stay in place.':'Original AIPI layout verified. Installing replaces Muse with Field Dex. Keep the recovery file private.')
 buttons('backup','cancel')
}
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
 const blob=await snapshot(read,key,parts.length===1)
 const out=await handle.createWritable();await out.write(blob);await out.close()
 const file=await handle.getFile()
 check(await sha(await file.arrayBuffer())===await sha(await blob.arrayBuffer()),'Backup readback mismatch')
 await unpack(file,key)
 show('Recovery file verified. Keep the cable connected and the computer awake until all checks finish.')
 buttons('commit','cancel')
})
bind('commit',async()=>{
 check(key===await checkBoard(loader,files,read),'Device changed')
 modified=true
 await apply(parts,loader,read,show)
 await close(true)
 show(recovery?'Restore verified. Check the device screen.':'Flash verified. Check startup on the device. A fresh install begins with the professor.',1)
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
 buttons('connect','restore')
}
start().catch(e=>show(e.message))
