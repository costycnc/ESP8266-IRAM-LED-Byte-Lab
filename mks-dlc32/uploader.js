
// Minimal didactic: choose chip, addresses change. Bytes visible in table.
const log=t=>{const e=document.getElementById('log');e.textContent+=t+'\n';e.scrollTop=e.scrollHeight};
const sleep=ms=>new Promise(r=>setTimeout(r,ms));
const chips={
 '8266':{iram:0x40100000,entry:0x4010000C,righe:[
  ['10 03 00 60','.word 0x60000310','GPIO_ENABLE_W1TS'],
  ['04 03 00 60','.word 0x60000304','GPIO_OUT_W1TS'],
  ['14 09 00 60','.word 0x60000914','WDT_FEED'],
  ['21 FD FF','l32r a2,[iram+0]','load ENABLE'],
  ['42 A0 20','movi a4,32','mask GPIO5 D3'],
  ['49 02','s32i.n a4,a2,0','pin output'],
  ['21 FC FF','l32r a2,[iram+4]','load OUT_W1TS'],
  ['49 02','s32i.n a4,a2,0','LED ON'],
  ['62 A0 73','movi a6,0x73','watchdog key'],
  ['21 FB FF','loop: l32r a2,[iram+8]','load WDT_FEED'],
  ['69 02','s32i.n a6,a2,0','watchdog alive'],
  ['C6 FD FF','j loop','repeat'],
  ['00 00 00 00','.word 0','padding']]},
 '32':{iram:0x40080000,entry:0x40080014,righe:[
  ['24 40 F4 3F','.word 0x3FF44024','GPIO_ENABLE_W1TS'],
  ['08 40 F4 3F','.word 0x3FF44008','GPIO_OUT_W1TS'],
  ['A0 80 F4 3F','.word 0x3FF480A0','RTC_WDT_FEED'],
  ['A1 3A D8 50','.word 0x50D83AA1','WDT unlock key'],
  ['00 00 00 80','.word 0x80000000','WDT feed bit31'],
  ['21 FB FF','l32r a2,[iram+0]','load ENABLE'],
  ['42 A0 10','movi a4,16','mask GPIO4'],
  ['49 02','s32i.n a4,a2,0','pin output'],
  ['21 FA FF','l32r a2,[iram+4]','load OUT'],
  ['49 02','s32i.n a4,a2,0','LED ON'],
  ['21 F9 FF','l32r a2,[iram+8]','load WDT_FEED'],
  ['31 FA FF','l32r a3,[iram+12]','load unlock key'],
  ['39 12','s32i.n a3,a2,4','unlock WDT'],
  ['61 F9 FF','l32r a6,[iram+16]','load feed bit'],
  ['69 02','loop: s32i.n a6,a2,0','feed WDT'],
  ['86 FE FF','j loop','repeat'],
  ['00 00 00','.word 0','padding to 52']]}
};
let chip=chips[document.getElementById('chip').value];
function mostra(){
 const t=document.getElementById('tabella'); let a=chip.iram;
 t.innerHTML='<tr><th>Address</th><th>Opcode</th><th>ASM</th><th>Meaning</th></tr>'+chip.righe.map((r,i)=>{
  const n=r[0].split(' ').length, addr='0x'+a.toString(16).toUpperCase().padStart(8,'0'); a+=n;
  return `<tr><td>${addr}</td><td><input id="op${i}" value="${r[0]}" size="18"></td><td>${r[1]}</td><td>${r[2]}</td></tr>`}).join('');
}
document.getElementById('chip').onchange=e=>{chip=chips[e.target.value];mostra();log('Chip '+e.target.value+' IRAM 0x'+chip.iram.toString(16).toUpperCase())};
mostra();
function pezzo(){const b=[];chip.righe.forEach((r,i)=>document.getElementById('op'+i).value.trim().split(/\s+/).forEach(h=>b.push(parseInt(h,16))));return new Uint8Array(b)}
let port=null,writer=null,reader=null,attesa=null;
const leggiChunk=()=>attesa||(attesa=reader.read().then(r=>{attesa=null;return r}));
function resetPort(m){port=writer=reader=null;log(m)}
async function apriResetSync(){
 if(!port){port=await navigator.serial.requestPort();await port.open({baudRate:115200});writer=port.writable.getWriter();reader=port.readable.getReader();port.addEventListener('disconnect',()=>resetPort('USB disconnected'));log('1. WebSerial open')}
 else log('1. Port already open');
 await port.setSignals({dataTerminalReady:false,requestToSend:true});await sleep(100);
 await port.setSignals({dataTerminalReady:true,requestToSend:false});await sleep(50);
 await port.setSignals({dataTerminalReady:false,requestToSend:false});await sleep(400);
 // ESP32/MKS: USB can disappear/reappear at reset. Reopen same port.
 try{await port.setSignals({dataTerminalReady:false,requestToSend:false})}catch(e){
  log('USB reappearing, reopening...');
  try{writer.releaseLock();reader.releaseLock()}catch(_){}
  for(let i=0;i<20;i++){try{await port.open({baudRate:115200});break}catch(_){await sleep(300)}}
  writer=port.writable.getWriter();reader=port.readable.getReader();attesa=null;log('USB reopened')}
 log('2. Reset bootloader');
 const d=new Uint8Array(36).fill(0x55);d.set([7,7,0x12,0x20]);
 let r=[];
 for(let tentativo=1;tentativo<=20;tentativo++){
    await writer.write(new Uint8Array([0xC0,0,8,0x24,0,0,0,0,0,...d,0xC0]));
  let start=Date.now();
  while(Date.now()-start<500){const x=await Promise.race([leggiChunk(),sleep(100).then(()=>null)]);if(!x||!x.value)continue;r.push(...x.value);
   const s=r.findIndex((b,i)=>b==0xC0&&r[i+1]==1&&r[i+2]==8);
   if(s>=0&&r.includes(0xC0,s+3)){r=r.slice(s,r.indexOf(0xC0,s+3)+1);tentativo=99;break}}
  if(tentativo==99)break;
 }
 log('2b. SYNC reply: '+r.map(b=>b.toString(16).padStart(2,'0').toUpperCase()).join(' '));
}
const le32=n=>[n&255,(n>>8)&255,(n>>16)&255,(n>>24)&255];
document.getElementById('vai').onclick=async()=>{try{
 await apriResetSync();const p=pezzo();let c=0xEF;for(const b of p)c^=b;
 await writer.write(new Uint8Array([0xC0,0,5,16,0,0,0,0,0,...le32(p.length),1,0,0,0,...le32(p.length),...le32(chip.iram),0xC0]));await sleep(100);log('3. MEM_BEGIN IRAM 0x'+chip.iram.toString(16).toUpperCase());
 await writer.write(new Uint8Array([0xC0,0,7,p.length+16,0,c,0,0,0,...le32(p.length),0,0,0,0,0,0,0,0,0,0,0,0,...p,0xC0]));await sleep(100);log('4. MEM_DATA '+p.length+' bytes');
 await writer.write(new Uint8Array([0xC0,0,6,8,0,0,0,0,0,0,0,0,0,...le32(chip.entry),0xC0]));log('5. MEM_END entry 0x'+chip.entry.toString(16).toUpperCase());
}catch(e){resetPort('Error: '+e.message)}};
