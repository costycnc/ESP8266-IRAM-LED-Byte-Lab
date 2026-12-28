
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
document.getElementById('chip').onchange=e=>{chip=chips[e.target.value];log('Chip '+e.target.value+' IRAM 0x'+chip.iram.toString(16).toUpperCase())};
let port=null,writer=null,reader=null,attesa=null,portBaud=null;
const leggiChunk=()=>attesa||(attesa=reader.read().then(r=>{attesa=null;return r}));
function resetPort(m){port=writer=reader=null;portBaud=null;log(m)}
async function apriResetSync(){
 const baud=document.getElementById('chip').value=='8266'?74880:115200;
 if(port&&portBaud!=baud){
  log('MCU changed: reopening USB at '+baud+' baud');
  try{writer.releaseLock();reader.releaseLock()}catch(_){}
  try{await port.close()}catch(_){}
  writer=reader=null;attesa=null;portBaud=null;
 }
 if(!port||!writer){
  if(!port){port=await navigator.serial.requestPort();port.addEventListener('disconnect',()=>resetPort('USB disconnected'))}
  await port.open({baudRate:baud});portBaud=baud;writer=port.writable.getWriter();reader=port.readable.getReader();log('1. WebSerial open at '+baud+' baud')
 }
 else log('1. Port already open');
 await port.setSignals({dataTerminalReady:false,requestToSend:true});await sleep(100);
 await port.setSignals({dataTerminalReady:true,requestToSend:false});await sleep(50);
 await port.setSignals({dataTerminalReady:false,requestToSend:false});await sleep(400);
 // ESP32/MKS: USB can disappear/reappear at reset. Reopen same port.
 try{await port.setSignals({dataTerminalReady:false,requestToSend:false})}catch(e){
  log('USB reappearing, reopening...');
  try{writer.releaseLock();reader.releaseLock()}catch(_){}
  for(let i=0;i<20;i++){try{await port.open({baudRate:baud});break}catch(_){await sleep(300)}}
  writer=port.writable.getWriter();reader=port.readable.getReader();attesa=null;portBaud=baud;log('USB reopened')}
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
 return r.length>0;
}
const le32=n=>[n&255,(n>>8)&255,(n>>16)&255,(n>>24)&255];

const agenti={'8266':{entry:0x4010000C,byte:[0, 0, 0, 96, 28, 0, 0, 96, 20, 9, 0, 96, 33, 253, 255, 49, 253, 255, 65, 253, 255, 82, 160, 115, 89, 4, 88, 3, 80, 80, 116, 22, 37, 255, 104, 2, 96, 96, 116, 12, 7, 130, 160, 4, 88, 3, 80, 80, 116, 22, 117, 255, 88, 2, 80, 80, 116, 128, 85, 1, 112, 120, 65, 80, 119, 32, 11, 136, 86, 72, 254, 92, 37, 87, 150, 16, 152, 7, 12, 72, 153, 2, 144, 152, 65, 11, 136, 86, 88, 255, 198, 237, 255, 12, 9, 12, 72, 88, 3, 80, 80, 116, 22, 117, 255, 88, 2, 80, 80, 116, 128, 85, 1, 144, 152, 65, 80, 153, 32, 11, 136, 86, 72, 254, 153, 7, 198, 228, 255, 0, 0, 0]},'32':{entry:0x40080014,byte:[0, 0, 244, 63, 28, 0, 244, 63, 160, 128, 244, 63, 161, 58, 216, 80, 0, 0, 0, 128, 33, 251, 255, 49, 251, 255, 65, 251, 255, 161, 251, 255, 169, 20, 161, 251, 255, 169, 4, 88, 3, 80, 80, 116, 22, 85, 255, 104, 2, 96, 96, 116, 12, 7, 12, 72, 88, 3, 80, 80, 116, 22, 117, 255, 88, 2, 80, 80, 116, 128, 85, 1, 112, 120, 65, 80, 119, 32, 11, 136, 86, 72, 254, 92, 37, 87, 150, 16, 152, 7, 12, 72, 153, 2, 144, 152, 65, 11, 136, 86, 88, 255, 198, 238, 255, 12, 9, 12, 72, 88, 3, 80, 80, 116, 22, 117, 255, 88, 2, 80, 80, 116, 128, 85, 1, 144, 152, 65, 80, 153, 32, 11, 136, 86, 72, 254, 153, 7, 198, 229, 255, 0, 0, 0]}};
function chipPopup(title,html){
 document.getElementById('popuptitle').textContent=title;
 document.getElementById('popupcontent').innerHTML=html;
 document.getElementById('popup').style.display='block';
}
async function leggiMagicChip(){
 await writer.write(new Uint8Array([0xC0,0,0x0A,4,0,0,0,0,0,...le32(0x40001000),0xC0]));
 let r=[],start=Date.now();
 while(Date.now()-start<1200){
  const x=await Promise.race([leggiChunk(),sleep(100).then(()=>null)]);
  if(!x||!x.value)continue;
  r.push(...x.value);
  const i=r.findIndex((b,j)=>b==0xC0&&r[j+1]==1&&r[j+2]==0x0A);
  if(i>=0&&r.length>=i+9)return (r[i+5]|r[i+6]<<8|r[i+7]<<16|r[i+8]<<24)>>>0;
 }
 return null;
}
async function invia(p,entry){
 const selected=document.getElementById('chip').value;
 const selectedName=selected=='8266'?'ESP8266':'ESP32 / MKS-DLC32';
 if(!await apriResetSync()){
  chipPopup('MCU not recognized','<p style="color:#b00020"><b>The board did not answer as '+selectedName+'.</b></p><p>The selected MCU may be wrong, or the board is not in the ROM bootloader. The agent was <b>not</b> installed.</p><p>Check the MCU selector, USB cable and board, then try again.</p>');
  log('Stopped: no SYNC reply for selected '+selectedName);
  return;
 }
 const magic=await leggiMagicChip();
 const detected=magic==0xFFF0C101?'8266':magic==0x00F01D83?'32':null;
 const detectedName=detected=='8266'?'ESP8266':detected=='32'?'ESP32 / MKS-DLC32':'unknown MCU';
 log('Chip magic '+hex(magic||0)+' = '+detectedName);
 if(detected!=selected){
  chipPopup('Wrong MCU selected','<p style="color:#b00020"><b>You selected '+selectedName+', but the board answered as '+detectedName+'.</b></p><p>The agent was <b>not</b> installed.</p><p>'+(detected?'Change the MCU selector to <b>'+detectedName+'</b> and click <b>Install agent IRAM</b> again.':'This page supports only ESP8266 and classic ESP32.')+'</p>');
  return;
 }
 let c=0xEF;for(const x of p)c^=x;
 await writer.write(new Uint8Array([0xC0,0,5,16,0,0,0,0,0,...le32(p.length),1,0,0,0,...le32(p.length),...le32(chip.iram),0xC0]));await sleep(100);
 await writer.write(new Uint8Array([0xC0,0,7,p.length+16,0,c,0,0,0,...le32(p.length),0,0,0,0,0,0,0,0,0,0,0,0,...p,0xC0]));await sleep(100);
 await writer.write(new Uint8Array([0xC0,0,6,8,0,0,0,0,0,0,0,0,0,...le32(entry),0xC0]));log('agent running')}
document.getElementById('agent').onclick=async()=>{try{const a=agenti[document.getElementById('chip').value];await invia(new Uint8Array(a.byte),a.entry)}catch(e){resetPort('Error: '+e.message)}};

const regs={'8266':{enable:0x6000030C,out:0x60000300,iomux:0x60000840},'32':{enable:0x3FF44020,out:0x3FF44004,iomux:0x3FF49048}};
const hex=n=>'0x'+n.toString(16).toUpperCase().padStart(8,'0');
function makeBits(id,name){const d=document.getElementById(id);d.innerHTML='';for(let i=31;i>=0;i--){const l=document.createElement('label');l.style.display='inline-block';l.style.textAlign='center';l.innerHTML=i+'<br><input type=checkbox id='+name+i+'>';d.appendChild(l)}}
makeBits('enablebits','enable');makeBits('outbits','out');makeBits('iomuxbits','iomux');makeBits('custombits','custom');
function showAddr(){const r=regs[document.getElementById('chip').value];document.getElementById('enableaddr').textContent=hex(r.enable);document.getElementById('outaddr').textContent=hex(r.out);document.getElementById('iomuxaddr').textContent=hex(r.iomux)}
function legendHtml(){return document.getElementById('chip').value=='8266'?
'ESP8266 GPIO5/D3<br>'+
'bit31-9 = reserved, no documented function<br>'+
'bit8 + bit5-4 = pin function: 0 = GPIO5, 1 = CLK_RTC, 2-7 = not documented for GPIO5<br>'+
'bit7 = internal pull-up: a small resistor/spring that gently pulls the pin toward 3.3 V<br>'+
'bit6 = pull-up2, a second internal pull-up; it is not a pull-down<br>'+
'bit3 = pull-up in sleep: the same small spring toward 3.3 V, but in sleep<br>'+
'bit2 = pull-up2 in sleep<br>'+
'bit1 = pin behavior in sleep<br>'+
'bit0 = OE, pad output switch<br>'+
'ESP8266 has no internal pull-down on GPIO5: an external resistor is needed<br>'+
'value 0x00000000 = GPIO5 function, no pull-up':
'ESP32 GPIO4/SCL<br>'+
'bit31-15 = reserved, no documented function<br>'+
'bit14-12 = MCU_SEL: these three switches choose the pin’s job<br>'+
'&nbsp;&nbsp;&nbsp;&nbsp;000 = GPIO4: simple pin, controlled by ENABLE/OUT<br>'+
'&nbsp;&nbsp;&nbsp;&nbsp;001 = HSPIHD: fast SPI HD signal, direct without the GPIO matrix<br>'+
'&nbsp;&nbsp;&nbsp;&nbsp;010 = GPIO4 via GPIO matrix: the pin can receive signals from internal peripherals<br>'+
'&nbsp;&nbsp;&nbsp;&nbsp;011 = HS2_DATA1: data line 1 for SD/SDIO<br>'+
'&nbsp;&nbsp;&nbsp;&nbsp;100 = SD_DATA1: another SD/SDIO data line 1, not a simple GPIO<br>'+
'&nbsp;&nbsp;&nbsp;&nbsp;101 = EMAC_TX_ER: Ethernet transmit-error signal<br>'+
'&nbsp;&nbsp;&nbsp;&nbsp;110 = no documented function<br>'+
'&nbsp;&nbsp;&nbsp;&nbsp;111 = no documented function<br>'+
'bit11-10 = FUN_DRV, electrical drive strength when the pin is an output: it does not change 0/1, it changes how much current the pin can push and how fast the voltage rises/falls with a load or cable<br>'+
'&nbsp;&nbsp;&nbsp;&nbsp;00 = minimum: less current, slower edges<br>'+
'&nbsp;&nbsp;&nbsp;&nbsp;01 = low-medium<br>'+
'&nbsp;&nbsp;&nbsp;&nbsp;10 = medium-high<br>'+
'&nbsp;&nbsp;&nbsp;&nbsp;11 = maximum: more current, faster edges, more noise<br>'+
'bit9 = FUN_IE, input enable: opens the pin’s ear; without it, the chip does not read the voltage coming from outside<br>'+
'bit8 = FUN_WPU, internal pull-up: a small resistor/spring that gently pulls the pin toward 3.3 V<br>'+
'bit7 = FUN_WPD, internal pull-down: a small resistor/spring that gently pulls the pin toward 0 V<br>'+
'bit6-5 = MCU_DRV, the same electrical drive strength, but used in sleep<br>'+
'&nbsp;&nbsp;&nbsp;&nbsp;00 = minimum in sleep: less current<br>'+
'&nbsp;&nbsp;&nbsp;&nbsp;01 = low-medium in sleep<br>'+
'&nbsp;&nbsp;&nbsp;&nbsp;10 = medium-high in sleep<br>'+
'&nbsp;&nbsp;&nbsp;&nbsp;11 = maximum in sleep: more current<br>'+
'bit4 = MCU_IE, input enable in sleep: opens the pin’s ear in sleep<br>'+
'bit3 = MCU_WPU, pull-up in sleep: small spring toward 3.3 V in sleep<br>'+
'bit2 = MCU_WPD, pull-down in sleep: small spring toward 0 V in sleep<br>'+
'bit1 = SLP_SEL: when it is 1, the sleep settings above apply in sleep<br>'+
'bit0 = MCU_OE: opens the pin’s mouth in sleep'}

function enableHtml(){
 const c=document.getElementById('chip').value,r=regs[c];
 const esempio=c=='8266'?'GPIO5/D3 is bit5: mask 32, that is 0x00000020':'GPIO4/SCL is bit4: mask 16, that is 0x00000010';
 const extra=c=='8266'?'On ESP8266 this drawer controls GPIO0-GPIO15. GPIO16 is special and lives in separate RTC registers; bits17-31 are not normal pins.':'On ESP32 this drawer controls GPIO0-GPIO31. GPIO32-GPIO39 live in a separate ENABLE1; GPIO34-GPIO39 are input-only and cannot become outputs.';
 return '<p><b>ENABLE '+hex(r.enable)+' is the mouth of the pins.</b></p>'+
 '<p>Each bit has the same number as the GPIO: bit0 = GPIO0, bit1 = GPIO1, bit2 = GPIO2, and so on. '+esempio+'.</p>'+
 '<p>When a pin’s switch is at <b>1</b>, that pin is an output and can push out the level decided by OUT.</p>'+
 '<p>When it is at <b>0</b>, that pin does not push out. It can listen if IOMUX has opened its ear, or stay almost free, apart from pull-up, pull-down, or another function.</p>'+
 '<p>ENABLE alone does not say whether the pin is high or low: it only opens the mouth. OUT decides the level. And first IOMUX must have given the pin the right job.</p>'+
 '<p>'+extra+'</p>'+
 '<p>Careful: this page writes the whole 32-bit register. Read first, then change one bit at a time, otherwise you can turn off outputs that were already on. Do not casually touch flash, boot, serial bits, or pins connected to motors and relays.</p>';
}
function outHtml(){
 const c=document.getElementById('chip').value,r=regs[c];
 const esempio=c=='8266'?'To turn on the LED on GPIO5/D3: ENABLE bit5 = 1 and OUT bit5 = 1. To turn it off: OUT bit5 = 0.':'To turn on the LED on GPIO4/SCL: ENABLE bit4 = 1 and OUT bit4 = 1. To turn it off: OUT bit4 = 0.';
 const extra=c=='8266'?'On ESP8266 this drawer controls GPIO0-GPIO15; GPIO16 lives in separate RTC registers.':'On ESP32 this drawer controls GPIO0-GPIO31; GPIO32-GPIO39 live in a separate OUT1.';
 return '<p><b>OUT '+hex(r.out)+' is the word the pin must say.</b></p>'+
 '<p>Each bit has the same number as the GPIO: bit0 = GPIO0, bit1 = GPIO1, bit2 = GPIO2, and so on.</p>'+
 '<p>When a pin’s switch is at <b>1</b>, the desired level is high, about 3.3 V.</p>'+
 '<p>When it is at <b>0</b>, the desired level is low, about 0 V.</p>'+
 '<p>But OUT is heard outside only if ENABLE has opened that pin’s mouth and IOMUX has given it the GPIO job. If ENABLE is 0, OUT can even be 1, but the pin does not push.</p>'+
 '<p>'+esempio+'</p>'+
 '<p>OUT is the level commanded inside the chip, not a reliable measurement of the real voltage on the wire. To read what really arrives from outside, you need the IN drawer and input enable open in IOMUX.</p>'+
 '<p>'+extra+'</p>'+
 '<p>Careful: this page writes the whole 32-bit register. Read first, then change one bit at a time.</p>';
}
function caselle8(v){
 let h='';
 for(let i=7;i>=0;i--){const on=(v>>i)&1;h+='<td style="width:26px;height:26px;text-align:center;border:2px solid #333;background:'+(on?'#222':'#eee')+';color:'+(on?'white':'#555')+';font-weight:bold">'+on+'</td>'}
 return h;
}
function tabellaBinaria(){
 let h='<table style="border-collapse:separate;border-spacing:3px;font-family:monospace"><tr>';
 for(const n of [128,64,32,16,8,4,2,1])h+='<td style="width:26px;text-align:center;font-size:12px">'+n+'</td>';
 h+='<td></td></tr>';
 for(const v of [0,1,2,3,4])h+='<tr>'+caselle8(v)+'<td style="padding-left:8px;font-size:18px"><b>= '+v+'</b></td></tr>';
 return h+'</table>';
}
function bloccoQuiz(v){
 let h='<table style="border-collapse:separate;border-spacing:3px;font-family:monospace"><tr>';
 for(const n of [128,64,32,16,8,4,2,1])h+='<td style="width:26px;text-align:center;font-size:12px">'+n+'</td>';
 return h+'</tr><tr>'+caselle8(v)+'</tr></table>';
}
function rigaScomparti(n,testo){
 let h='<table style="border-collapse:separate;border-spacing:2px;font-family:monospace;margin:3px 0"><tr><td style="width:92px"><b>'+n+' compartments</b></td>';
 for(let i=0;i<n;i++)h+='<td style="width:13px;height:13px;border:1px solid #333;background:#eee"></td>';
 return h+'<td style="padding-left:8px">'+testo+'</td></tr></table>';
}
function detailsHtml(){
 const c=document.getElementById('chip').value,r=regs[c],a=agenti[c];
 const nome=c=='8266'?'ESP8266 GPIO5/D3':'ESP32 GPIO4/SCL';
 const baud=c=='8266'?'74880':'115200';
 const uart=c=='8266'?'FIFO 0x60000000, status 0x6000001C, watchdog 0x60000914':'FIFO 0x3FF40000, status 0x3FF4001C, watchdog RTC 0x3FF480A0';
 return '<p><b>You can use the page even without reading this explanation.</b></p>'+
 '<h3>Look at the machines you use every day</h3>'+
 '<p>In the morning you press a button and the coffee machine wakes up. It must know whether there is water, whether it is hot enough, and when to stop the pump. Then you turn on the TV with the remote: something inside must receive that signal and control the screen, light, and speakers.</p>'+
 '<p>The washing machine must know whether the water has reached the right level and whether it is hot enough; then it opens a valve, turns on the heater, and starts the drain pump. The car listens to its sensors and controls lights, fans, injectors, and motors. The PC listens to keyboard and mouse and controls screen, fans, and lights.</p>'+
 '<p>Different machines, different jobs, but inside each one a chip is always doing the same two things: listening to what happens outside and controlling something outside. Yes or no. On or off. Start or stop. Under layers and layers of libraries and functions, in the end something must open or close small switches.</p>'+
 '<h3>But temperature is not just on or off</h3>'+
 '<p>Here you might say: “Fine for a pump, but TV brightness is not just on or off. And water temperature can be 30, 40, 60 degrees. Volume, motor speed, and water level also change little by little.”</p>'+
 '<p>Right. But inside the chip, even that “little by little” becomes a number, and that number can be held by several switches together. The first switch is worth 1, the second 2, the third 4, the fourth 8. Each switch can only be down or up, but together they make many values.</p>'+
 '<p>The black boxes are the raised switches. Above each one is what it is worth; the light boxes are down and do not count:</p>'+
 tabellaBinaria()+
 '<p>See the <b>3</b>? The switch worth 2 and the switch worth 1 are raised: 2 + 1 = 3. By adding switches, the chip can hold larger and larger numbers and finer and finer measurements.</p>'+
 '<h3>Now it is your turn</h3>'+
 '<p>Look only at the black boxes and add the numbers written above them.</p>'+
 '<p><b>How much is it?</b></p>'+bloccoQuiz(5)+
 '<p><button data-answer="5" data-sum="4 + 1" data-value="9">9</button> <button data-answer="5" data-sum="4 + 1" data-value="5">5</button> <button data-answer="5" data-sum="4 + 1" data-value="4">4</button></p>'+
 '<p><b>How much is it?</b></p>'+bloccoQuiz(10)+
 '<p><button data-answer="10" data-sum="8 + 2" data-value="8">8</button> <button data-answer="10" data-sum="8 + 2" data-value="18">18</button> <button data-answer="10" data-sum="8 + 2" data-value="10">10</button></p>'+
 '<p><b>How much is it?</b></p>'+bloccoQuiz(13)+
 '<p><button data-answer="13" data-sum="8 + 4 + 1" data-value="11">11</button> <button data-answer="13" data-sum="8 + 4 + 1" data-value="26">26</button> <button data-answer="13" data-sum="8 + 4 + 1" data-value="13">13</button></p>'+
 '<p><b>Last one. How much is it?</b></p>'+bloccoQuiz(21)+
 '<p><button data-answer="21" data-sum="16 + 4 + 1" data-value="37">37</button> <button data-answer="21" data-sum="16 + 4 + 1" data-value="21">21</button> <button data-answer="21" data-sum="16 + 4 + 1" data-value="18">18</button></p>'+
 '<p>Without noticing, you have just seen the binary system. It is not a formula to memorize: they are switches worth 1, 2, 4, 8, 16, 32... Temperature, brightness, and speed enter the chip as numbers made with those switches.</p>'+
 '<p>And yet this is exactly what many students call the “difficult system.” Ask a student to explain it to you: many get scared and freeze before they even start. Not because they cannot understand it, but because nobody showed it to them like this, with black boxes, numbers above, and a small game. You, instead, have just used it.</p>'+
 '<h3>Inside the chip there is an electrician’s cabinet</h3>'+
 '<p>Imagine that chip as an electrician’s cabinet. Inside there are many drawers and compartments, each with its own label. That drawer is called a <b>register</b>. Its label is the <b>address</b>: for example, one of the drawers you will use here is '+hex(r.enable)+'.</p>'+
 '<p>In many drawers there are 32 small switches in a row. Those switches are called <b>bits</b>. Switch up = 1, switch down = 0. The checkboxes on this page are exactly those switches drawn on the screen.</p>'+
 '<p>In the game we used a drawer with 8 compartments. But chips also have drawers with 16 or 32 compartments. Each extra compartment doubles the possibilities:</p>'+
 rigaScomparti(8,'256 values, from 0 to 255')+
 rigaScomparti(16,'65,536 values, from 0 to 65,535')+
 rigaScomparti(32,'more than 4 billion values')+
 '<p>Always only 0 and 1. But with 32 small switches, the number held in a single drawer can become enormous.</p>'+
 '<h3>But not all drawers do the same job</h3>'+
 '<p>Here is the beauty. In some drawers, the switches work together and hold a number: a temperature, a brightness, a count. In other drawers, each switch has its own wire and controls a different thing.</p>'+
 '<table style="border-collapse:separate;border-spacing:3px;font-family:monospace"><tr><td style="width:150px"><b>Number drawer</b></td><td style="width:34px;height:26px;text-align:center;border:2px solid #333;background:#222;color:white"><b>1</b></td><td style="width:34px;height:26px;text-align:center;border:2px solid #333;background:#eee">0</td><td style="width:34px;height:26px;text-align:center;border:2px solid #333;background:#222;color:white"><b>1</b></td><td style="padding-left:8px">4 + 1 = <b>5</b></td></tr></table>'+
 '<table style="border-collapse:separate;border-spacing:3px;font-family:monospace"><tr><td style="width:150px"><b>Function drawer</b></td><td style="width:34px;height:26px;text-align:center;border:2px solid #333;background:#222;color:white"><b>1</b></td><td style="width:34px;height:26px;text-align:center;border:2px solid #333;background:#eee">0</td><td style="width:34px;height:26px;text-align:center;border:2px solid #333;background:#222;color:white"><b>1</b></td><td style="padding-left:8px">two LEDs shine</td></tr><tr><td></td><td style="text-align:center;font-size:12px"><span style="display:inline-block;width:20px;height:20px;border-radius:50%;background:#ffd400;border:2px solid #b8860b;box-shadow:0 0 12px 5px #ffd400"></span><br>LED A on</td><td style="text-align:center;font-size:12px"><span style="display:inline-block;width:20px;height:20px;border-radius:50%;background:#ddd;border:2px solid #999"></span><br>LED B off</td><td style="text-align:center;font-size:12px"><span style="display:inline-block;width:20px;height:20px;border-radius:50%;background:#ffd400;border:2px solid #b8860b;box-shadow:0 0 12px 5px #ffd400"></span><br>LED C on</td><td></td></tr></table>'+
 '<p>The boxes are the same, but behind them are different wires. If you write <b>5</b> in a number drawer, you have put in the number five. If you write <b>5</b> in a function drawer, you raise switches 4 and 1: two functions start, for example two pins can let their signal out.</p>'+
 '<p>ENABLE is exactly a function drawer: each of its switches is connected to the mouth of a pin. IOMUX instead decides a pin’s job and turns things like the ear and the small spring on or off. The drawer does not change shape: what changes is where the wires behind its switches go.</p>'+
 '<h3>And in the end, an LED shines</h3>'+
 '<p>All this does not stay a game of boxes. You raise the right switch in ENABLE and the pin’s mouth opens. You raise the same switch in OUT and the pin goes high. The small current reaches the LED and the LED shines.</p>'+
 '<p style="font-size:19px;text-align:center"><b>checkbox → switch → pin → LED on</b></p>'+
 '<p>It is the same story for the pump, the fan, and the motor: the thing connected outside changes, but inside the chip someone has raised or lowered a small switch.</p>'+
 '<p>Reading a register is like opening a drawer and looking at which switches are raised. Writing a register is like putting those switches in the chosen position. There are no parts that really move: they are electrical states in silicon, but the image keeps you from losing the path: every drawer is a real register and every switch is a real bit.</p>'+
 '<p><b>Registers are the bricks of everything</b>, yet almost nobody has ever told you that in a simple way. Almost nobody shows it to you like this, with a practical example: here you open a drawer, look at the switches, change one, and the pin responds before your eyes.</p>'+
 '<p>In fact, this simple bottom is often hidden from you under libraries, functions, and difficult words. Try it: ask a student whether they have ever heard of assembly language. Many get scared and freeze just hearing the word <b>ASM</b>.</p>'+
 '<p>And they are right, too. At school almost nobody put them in front of one single real thing: read a pin, control a pin, watch an LED respond. First come tons of principles, theories, and algorithms. The intention is educational and good, but the result can be the opposite: the student learns to fear the word, without ever touching the simplest brick.</p>'+
 '<p>Yet setting a bit in a register is exactly ASM. You do not need to start from a whole program: one pin, one drawer, one switch, and an LED that responds are enough. Explained like this, ASM is not scary. Instead, it leaves a simple map in your head that can stay for your whole life.</p>'+
 '<h3>That pin can be a pump or a sensor</h3>'+
 '<p>Now look at a single pin and imagine it as a door of the machine. On one side there may be a pump, an LED, or a motor to control: then the pin must speak outward. On the other side there may be a temperature sensor, a button, or a water level to listen to: then the pin must receive from outside.</p>'+
 '<p>It is the same door, but the job changes. That is why different drawers are needed: one chooses the job and opens the ear, one opens the mouth, one decides whether 0 or 1 must come out. When you see a pin, do not immediately think of a complicated function: ask yourself <b>is it listening to a sensor or controlling a pump?</b></p>'+
 '<p>You do not need to remember a thousand functions. When you look at a pin, ask only: <b>which drawer, which switch, what happens outside?</b></p>'+
 '<p>Maybe one day, when you are stuck, you will remember this program. Example: a CNC with an ESP32 board turns in only one direction. If the DIR signal reaches an ESP32 pin, you can test that pin directly, with an LED and its resistor or with the weak pull-up: set the DIR bit to 0 and 1 and watch whether the pin responds. If the LED changes, the chip and pin are doing their job and the fault is further on, toward cable, driver, or motor. If it does not change, the problem is earlier: pin function, ENABLE, configuration, or board.</p>'+
 '<h3>Three drawers control a pin</h3>'+
 '<p>A pin is like a door with a mouth and an ear. Almost all of its behavior passes through three drawers.</p>'+
 
 '<p><b>IOMUX '+hex(r.iomux)+'</b> chooses the pin’s job ('+nome+', SPI, SDIO, Ethernet...), opens or closes the ear, turns on the small spring upward or downward, and decides the electrical strength.</p>'+
 '<p><b>ENABLE '+hex(r.enable)+'</b> opens the mouth. If the pin’s bit is 1, the pin is an output; if it is 0, it does not push out.</p>'+
 '<p><b>OUT '+hex(r.out)+'</b> says what must come out of the mouth: 1 for the high level, 0 for the low level.</p>'+
 
 '<p>To turn on an LED, IOMUX gives the pin the GPIO job, ENABLE opens its mouth, and OUT tells it to go high. To read a button, the opposite happens: IOMUX opens the ear and turns on the small spring, ENABLE leaves the mouth closed, and you read the IN drawer. Here you see ENABLE, OUT, and IOMUX; if one day you need IN, you can read it as a custom register.</p>'+
 '<h3>A small spring holds the pin to one side</h3>'+
 '<p>A wire connected to nothing is like a door without a spring: it can be a little open, a little closed, and the chip reads 0 or 1 at random. The <b>pull-up</b> is a small spring that gently pulls the pin toward 3.3 V. The <b>pull-down</b> is the opposite spring: it gently pulls the pin toward 0 V.</p>'+
 '<p>The spring is weak on purpose. With a button, for example, the pull-up holds the pin at 1 when the button is open; when you press it, the button connects the pin to 0 V and easily wins over the small spring. That way the chip always knows which side the door is on.</p>'+
 '<h3>The LED can use the resistor already inside the chip</h3>'+
 '<p>Normally everyone says: “Put a small resistor in series with the LED, otherwise the pin pushes too much current and you can burn the LED or the chip.” That is true when the pin is a real strong output, that is ENABLE open and OUT at 1: it is like an open tap, and the resistor is the narrow pipe that limits the water.</p>'+
 '<p>But inside the chip there is already a very narrow pipe: the pull-up resistor. If the pin’s strong mouth stays closed (ENABLE = 0) and you turn on only the pull-up, the LED current must pass through that small internal resistor. The LED lights more weakly, but enough to see it in a tutorial and understand that the bit changed.</p>'+
 '<p>The same small current can be enough as a signal for modules that only listen and do not ask for power. It is not enough for motors, relays, lamps, or real loads: there you need real power and a suitable circuit.</p>'+
 '<p><b>But careful:</b> if you open ENABLE and set OUT to 1, the pin pushes strongly and the pull-up no longer protects it. For the weak LED without an external resistor, the current must pass only through the pull-up.</p>'+
 '<h3>The browser puts the agent in the chip’s live memory</h3>'+
 '<ol>'+
 '<li>The browser opens WebSerial at '+baud+' baud and resets the board into the ROM bootloader.</li>'+
 '<li>It sends <b>SYNC</b>: the handshake with the ROM.</li>'+
 '<li>It sends <b>MEM_BEGIN</b>: it tells the ROM “prepare '+a.byte.length+' bytes in RAM at address '+(c=='8266'?'0x40100000':'0x40080000')+'”.</li>'+
 '<li>It sends <b>MEM_DATA</b>: inside are the agent’s ASM machine bytes, already ready.</li>'+
 '<li>It sends <b>MEM_END</b> with entry '+hex(a.entry)+': the ROM jumps there and the ASM starts running.</li>'+
 '</ol>'+
 '<p>That live memory is called IRAM. Flash is not touched, and at reset the agent disappears.</p>'+
 '<h3>Then the agent waits for orders on the serial port</h3>'+
 '<p>The agent is a small infinite loop. It watches the UART ('+uart+'), feeds the watchdog so the board does not reset, and waits for two very simple commands:</p>'+
 '<ul>'+
 '<li><b>R + address</b>: reads 32 bits from that address and sends 4 bytes back to the browser.</li>'+
 '<li><b>W + address + value</b>: writes that 32-bit value to that address.</li>'+
 '</ul>'+
 '<p>Addresses and values travel little-endian: first the low byte, then the others. Inside the ASM there are addresses loaded with <b>l32r</b>, reads with <b>l32i</b>, and writes with <b>s32i</b> to the UART registers and to the address asked for by the browser.</p>'+
 '<h3>When you read the three drawers</h3>'+
 '<p>After installation, the ROM bootloader no longer answers: the ASM agent answers. When you click <b>Read ENABLE, OUT and IOMUX</b>, the browser asks for the three drawers one at a time:</p>'+
 '<ul><li>R '+hex(r.enable)+' → ENABLE</li><li>R '+hex(r.out)+' → OUT</li><li>R '+hex(r.iomux)+' → IOMUX</li></ul>'+
 '<p>Each 4-byte reply becomes 32 checkboxes. When you change a checkbox, the browser rebuilds the whole 32-bit value and immediately sends <b>W + address + new value</b>. That is why it is better to read first: that way you do not clear bits you had not seen.</p>'+
 '<p>In the end, that is all: the browser puts a small ASM worker in the chip’s live memory, then asks it over serial “read this drawer” or “write this drawer,” and you see the pin’s 32 real switches.</p>';
}
function warningHtml(){
 return '<p style="color:#b00020"><b>WARNING: this drawer has no legend.</b></p>'+
 '<p>ENABLE, OUT, and IOMUX above have a legend. A custom register, instead, is not explained or checked by the page: you must know what every bit does.</p>'+
 '<p>Using it is at your own risk. A wrong write can freeze or damage the chip, turn on unexpected outputs, and start motors, relays, heaters, or other connected parts.</p>'+
 '<p><b>If the board is installed on heavy machinery, direct control through registers can destroy the machine and even cause fatal accidents.</b></p>'+
 '<p>Use this program with awareness: read first, change one bit at a time, and do not connect it to dangerous loads while experimenting.</p>'+
 '<p><button id="confirmcustom">I understand, continue</button> <button id="cancelcustom">Cancel</button></p>';
}
function openPopup(tipo){
 const p=document.getElementById('popup');p.dataset.tipo=tipo;
 document.getElementById('popuptitle').textContent=tipo=='legend'?'Pin legend':tipo=='enable'?'ENABLE legend':tipo=='out'?'OUT legend':tipo=='warning'?'Custom register':'How ASM/IRAM works';
 document.getElementById('popupcontent').innerHTML=tipo=='legend'?legendHtml():tipo=='enable'?enableHtml():tipo=='out'?outHtml():tipo=='warning'?warningHtml():detailsHtml();
 p.style.display='block';
 if(tipo=='details'){
  document.querySelectorAll('[data-answer]').forEach(b=>b.onclick=()=>{
   const ok=b.dataset.value==b.dataset.answer;
   document.getElementById('answercontent').innerHTML=ok?'<b>You got it!</b><br>It is '+b.dataset.answer+': black boxes '+b.dataset.sum+'.<br><br>See? It was not fear. It was just looking at the black boxes.':'<b>Almost!</b><br>Look only at the black boxes and add the numbers above them.';
   document.getElementById('answerpopup').style.display='block';
  });
 }
 if(tipo=='warning'){
  document.getElementById('confirmcustom').onclick=()=>{closePopup();document.getElementById('custombox').style.display='block';document.getElementById('customaddr').focus()};
  document.getElementById('cancelcustom').onclick=closePopup;
 }
}
function closePopup(){document.getElementById('popup').style.display='none'}
document.getElementById('legend').onclick=()=>openPopup('legend');
document.getElementById('enablelegend').onclick=()=>openPopup('enable');
document.getElementById('outlegend').onclick=()=>openPopup('out');
document.getElementById('details').onclick=()=>openPopup('details');
document.getElementById('closepopup').onclick=closePopup;
document.getElementById('popup').onclick=e=>{if(e.target.id=='popup')closePopup()};
document.getElementById('closeanswer').onclick=()=>document.getElementById('answerpopup').style.display='none';
document.getElementById('answerpopup').onclick=e=>{if(e.target.id=='answerpopup')e.target.style.display='none'};
document.addEventListener('keydown',e=>{if(e.key=='Escape'){const a=document.getElementById('answerpopup');if(a.style.display=='block')a.style.display='none';else closePopup()}});
showAddr();document.getElementById('chip').addEventListener('change',()=>{showAddr();const p=document.getElementById('popup');if(p.style.display=='block')openPopup(p.dataset.tipo)});
async function readReg(a){await writer.write(new Uint8Array([82,...le32(a)]));let r=[];while(r.length<4){const x=await leggiChunk();if(x.value)r.push(...x.value)}return (r[0]|r[1]<<8|r[2]<<16|r[3]<<24)>>>0}
async function writeReg(a,v){await writer.write(new Uint8Array([87,...le32(a),...le32(v)]));log(hex(a)+' = '+hex(v))}
function setBits(name,v){for(let i=0;i<32;i++)document.getElementById(name+i).checked=!!(v&(1<<i));document.getElementById(name+'val').textContent=hex(v)}
function getBits(name){let v=0;for(let i=0;i<32;i++)if(document.getElementById(name+i).checked)v=(v|(1<<i))>>>0;return v}
document.getElementById('readboth').onclick=async()=>{const r=regs[document.getElementById('chip').value];setBits('enable',await readReg(r.enable));setBits('out',await readReg(r.out));setBits('iomux',await readReg(r.iomux));log('read both')};
for(const name of ['enable','out','iomux'])document.getElementById(name+'bits').onchange=async()=>{const r=regs[document.getElementById('chip').value],v=getBits(name);document.getElementById(name+'val').textContent=hex(v);await writeReg(r[name],v)};

let customAddr=null,customReady=false;
function setCustomEnabled(on){customReady=on;for(let i=0;i<32;i++)document.getElementById('custom'+i).disabled=!on}
setCustomEnabled(false);
document.getElementById('customopen').onclick=()=>openPopup('warning');
document.getElementById('customaddr').oninput=()=>{customAddr=null;setCustomEnabled(false);document.getElementById('customval').textContent=''};
document.getElementById('customread').onclick=async()=>{
 const a=Number(document.getElementById('customaddr').value.trim());
 if(!writer){log('Install the IRAM agent first');return}
 if(!Number.isInteger(a)||a<0||a>0xFFFFFFFF||a%4){log('Invalid address: use a 32-bit address that is a multiple of 4, for example 0x3FF4403C');return}
 customAddr=a>>>0;setBits('custom',await readReg(customAddr));setCustomEnabled(true);log('read custom '+hex(customAddr));
};
document.getElementById('custombits').onchange=async()=>{
 if(!customReady||customAddr===null)return;
 const v=getBits('custom');document.getElementById('customval').textContent=hex(v);await writeReg(customAddr,v);
};
document.getElementById('chip').addEventListener('change',()=>{customAddr=null;setCustomEnabled(false);document.getElementById('customval').textContent=''});
