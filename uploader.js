// ============================================================
// JS EXPLAINED, ONLY BYTES
// Chain: WebSerial -> reset bootloader -> MEM_BEGIN ->
// MEM_DATA with 40 numbers -> MEM_END -> LED D3 on.
// Each envelope: C0 start, header, data, C0 end.
// ============================================================
const log = t => { console.log(t); const el = document.getElementById('log'); el.textContent += t + '\n'; el.scrollTop = el.scrollHeight; };
const sleep = ms => new Promise(r => setTimeout(r, ms));


// OPCODE / ASM TABLE: change opcodes in the cells, then send.
const righe = [
  ['0x40100000','10 03 00 60','.word 0x60000310','GPIO_ENABLE_W1TS'],
  ['0x40100004','04 03 00 60','.word 0x60000304','GPIO_OUT_W1TS sets only bit5'],
  ['0x40100008','14 09 00 60','.word 0x60000914','WDT_FEED watchdog'],
  ['0x4010000C','21 FD FF','l32r a2,[0x40100000]','entry: load ENABLE'],
  ['0x4010000F','42 A0 20','movi a4,32','switch 5'],
  ['0x40100012','49 02','s32i.n a4,a2,0','D3 output'],
  ['0x40100014','21 FC FF','l32r a2,[0x40100004]','load GPIO_OUT_W1TS'],
  ['0x40100017','49 02','s32i.n a4,a2,0','write 32: LED ON'],
  ['0x40100019','62 A0 73','movi a6,0x73','watchdog key'],
  ['0x4010001C','21 FB FF','loop: l32r a2,[0x40100008]','load WDT_FEED'],
  ['0x4010001F','69 02','s32i.n a6,a2,0','watchdog I am alive'],
  ['0x40100021','06 FD FF','j loop','repeat forever'],
  ['0x40100024','00 00 00 00','.word 0','padding, do not remove'],
];
const tabella = document.getElementById('tabella');
tabella.innerHTML = '<tr><th>Address</th><th>Opcode bytes</th><th>ASM</th><th>Explanation</th></tr>' +
  righe.map((r,i) => `<tr${i === 4 ? ' style="background:#fffbe6"' : ''}><td>${r[0]}</td><td><input id="op${i}" value="${r[1]}" size="14"></td><td id="asm${i}">${r[2]}</td><td id="exp${i}">${r[3]}</td></tr>`).join('');

// Bit switches for the mask byte in row 4: 42 A0 XX.
const armadio = document.getElementById('armadio');
const nomiPin = ['GPIO0','GPIO1(TX)','GPIO2(LED)','GPIO3(RX)','GPIO4(D4)','GPIO5(D3)','GPIO6(flash)','GPIO7(flash)'];
armadio.innerHTML = '<b>Register drawer (8 switches -> byte XX in 42 A0 XX):</b><br>' +
  [7,6,5,4,3,2,1,0].map(b =>
    `<label style="margin-right:8px"><input type="checkbox" id="bit${b}" ${b === 5 ? 'checked' : ''}>bit${b} <small>${nomiPin[b]}</small></label>`
  ).join('') +
  '<div id="valoreBin" style="margin-top:4px"></div>';

function aggiornaValore(mask) {
  const hex = mask.toString(16).toUpperCase().padStart(2, '0');
  const bin = mask.toString(2).padStart(8, '0');
  document.getElementById('asm4').textContent = 'movi a4,' + mask;
  document.getElementById('exp4').textContent = 'mask ' + mask + ' (0x' + hex + ')';
  document.getElementById('valoreBin').textContent = `Binary: ${bin} | Decimal: ${mask} | Hex: 0x${hex}`;
}

function aggiornaDaSwitch() {
  let mask = 0;
  for (let b = 0; b < 8; b++) {
    if (document.getElementById('bit' + b).checked) mask |= 1 << b;
  }
  const hex = mask.toString(16).toUpperCase().padStart(2, '0');
  document.getElementById('op4').value = '42 A0 ' + hex;
  aggiornaValore(mask);
}

[7,6,5,4,3,2,1,0].forEach(b =>
  document.getElementById('bit' + b).onchange = aggiornaDaSwitch
);
document.getElementById('op4').oninput = () => {
  const parti = document.getElementById('op4').value.trim().split(/\s+/);
  if (parti.length !== 3 || !/^42$/i.test(parti[0]) || !/^A0$/i.test(parti[1]) || !/^[\da-f]{1,2}$/i.test(parti[2])) return;
  const mask = parseInt(parti[2], 16);
  for (let b = 0; b < 8; b++) {
    document.getElementById('bit' + b).checked = !!(mask & (1 << b));
  }
  aggiornaValore(mask);
};
aggiornaValore(0x20);

// ON/OFF by hand in the table: row 0x40100004, 04=W1TS sets bit5, 08=W1TC clears bit5.

// Read opcodes from the table and build pezzo, only numbers.
function pezzoDaTabella() {
  const bytes = [];
  righe.forEach((r,i) => {
    document.getElementById('op'+i).value.trim().split(/\s+/)
      .forEach(h => bytes.push(parseInt(h, 16)));
  });
  console.log('pezzo from table:', bytes.length, 'bytes', bytes);
  return new Uint8Array(bytes);
}

let port = null, writer = null, reader = null;

function resetPort(msg) {
  port = null; writer = null; reader = null;
  log(msg || 'Port closed/disconnected - click again to choose port');
}

document.getElementById('vai').onclick = async () => {
 try {

  // 1. WEBSERIAL: browser asks for the COM port, pipe at 115200 bit/s.
  if (!port) {
    port = await navigator.serial.requestPort();
    await port.open({ baudRate: 115200 });
    writer = port.writable.getWriter();
    reader = port.readable.getReader();
    port.addEventListener('disconnect', () => resetPort('USB disconnected - port forgotten, click to choose again'));
    log('1. WebSerial open');
  } else {
    log('1. Port already open - reusing it');
    console.log('DEBUG: reusing port, no requestPort');
  }

  // 2. RESET BOOTLOADER: DTR/RTS move GPIO0 and RESET.
  // GPIO0 low while the board restarts = it listens on serial.
  await port.setSignals({ dataTerminalReady: false, requestToSend: true });
  await sleep(100);
  await port.setSignals({ dataTerminalReady: true, requestToSend: false });
  await sleep(50);
  await port.setSignals({ dataTerminalReady: false, requestToSend: false });
  await sleep(100);
  log('2. Reset bootloader done');
  await sleep(300); // let boot-log bytes pass before SYNC

  // 2b. SYNC with chip: question and reply read.
  // Envelope command 0x08, data 07 07 12 20 + 32 times 55.
  const syncDati = new Uint8Array(36).fill(0x55);
  syncDati.set([0x07, 0x07, 0x12, 0x20]);
  console.log('DEBUG: writing SYNC envelope');
  await writer.write(new Uint8Array([
    0xC0, 0x00, 0x08, 0x24, 0x00, 0x00, 0x00, 0x00, 0x00,
    ...syncDati, 0xC0
  ]));
  // Read reply until C0 ... C0 arrives with 01 08 inside.
  let risposta = [];
  const inizio = Date.now();
  while (Date.now() - inizio < 3000) {
    const letto = await Promise.race([
      reader.read(),
      sleep(500).then(() => null)
    ]);
    if (!letto) { console.log('SYNC: nessun bytes da chip, aspetto...'); continue; }
    const { value } = letto;
    console.log('SYNC bytes arrivati:', value);
    if (value) risposta.push(...value);
    // Ignore boot-log bytes before the real SYNC reply: C0 01 08 ... C0
    const start = risposta.findIndex((b,i) => b === 0xC0 && risposta[i+1] === 0x01 && risposta[i+2] === 0x08);
    if (start > 0) risposta = risposta.slice(start);
    if (start >= 0 && risposta.length > 3 && risposta.includes(0xC0, 3)) {
      risposta = risposta.slice(0, risposta.indexOf(0xC0, 3) + 1);
      break;
    }
  }
  log('2b. SYNC chip reply: ' + risposta.map(b => b.toString(16).padStart(2,'0').toUpperCase()).join(' '));

  // 3. MEM_BEGIN, solo bytes: prepara IRAM, arrivano 40 bytes.
  await writer.write(new Uint8Array([
    0xC0,                    // envelope start
    0x00,                    // request from PC
    0x05,                    // command MEM_BEGIN
    0x10, 0x00,              // data length: 16 bytess
    0x00, 0x00, 0x00, 0x00,  // checksum: 0
    0x28, 0x00, 0x00, 0x00,  // total code: 40 bytess
    0x01, 0x00, 0x00, 0x00,  // blocks: 1
    0x28, 0x00, 0x00, 0x00,  // block size: 40
    0x00, 0x00, 0x10, 0x40,  // IRAM address 0x40100000
    0xC0                     // envelope end
  ]));
  await sleep(100);
  log('3. MEM_BEGIN sent');

  // 4. MEM_DATA: pezzo read from opcode table, checksum computed.
  const pezzo = pezzoDaTabella();
  let checksum = 0xEF;
  for (const b of pezzo) checksum ^= b;
  console.log('pezzo checksum:', checksum.toString(16).toUpperCase());
  await writer.write(new Uint8Array([
    0xC0, 0x00, 0x07, 0x38, 0x00, checksum, 0x00, 0x00, 0x00,
    0x28,0x00,0x00,0x00, 0x00,0x00,0x00,0x00,
    0x00,0x00,0x00,0x00, 0x00,0x00,0x00,0x00,
    ...pezzo, 0xC0
  ]));
  await sleep(100);
  log('4. MEM_DATA sent from table');

  // 5. MEM_END, solo bytes: esegui da entry 0x4010000C.
  await writer.write(new Uint8Array([
    0xC0,                    // envelope start
    0x00,                    // request from PC
    0x06,                    // command MEM_END
    0x08, 0x00,              // data length: 8 bytess
    0x00, 0x00, 0x00, 0x00,  // checksum: 0
    0x00, 0x00, 0x00, 0x00,  // 0 = execute now
    0x0C, 0x00, 0x10, 0x40,  // entry 0x4010000C
    0xC0                     // envelope end
  ]));
  log('5. MEM_END sent. If LED D3 is on, it worked.');
} catch (e) {
  console.error(e);
  resetPort('Error: ' + e.message + ' - port forgotten, click to choose again');
 }
};
