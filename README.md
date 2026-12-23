# ESP8266 IRAM LED Byte Lab

[![Watch the demo on YouTube](https://img.youtube.com/vi/0Hh-CQPV2CI/hqdefault.jpg)](https://www.youtube.com/shorts/0Hh-CQPV2CI)



**Turn on an LED with no libraries, no C, no compiler, no IDE. Only a browser and numbers.**

One HTML file (about 6 KB) sends raw Xtensa machine bytes from the browser,
through WebSerial, into the ESP8266 IRAM, and executes them there.
Flash is never touched: at restart the code disappears and the board runs
whatever was in flash before.

Change one number in the opcode table and a different pin lights up.
Add two masks together and two LEDs light up. That is the whole lesson.

## The chain

```text
browser -> WebSerial -> reset into ROM bootloader -> SYNC
        -> MEM_BEGIN -> MEM_DATA (40 numbers) -> MEM_END
        -> bytes in IRAM -> register -> pin -> LED
```

## Hardware

- Wemos D1 (Uno form) or any ESP8266 board with USB serial
- LED, long leg to **D3 (GPIO5)**, short leg to **GND**
- Optional second LED on **D4 (GPIO4)** for the mask experiments
- Chrome or Edge (WebSerial), page opened from `file://` or `https://`

## How to run

1. Open `index.html` in Chrome/Edge.
2. Click **Send bytes into IRAM**.
3. Choose the USB serial port (for example `USB Serial COM5`).
4. The external LED on D3 turns on.
5. The port stays open and is reused: edit an opcode in the table,
   click again, see the result immediately.

## The three envelopes

Bytes travel in SLIP envelopes: `C0` start, `C0` end, 2 bytes total.
Inside: direction (`00` request), command, data length, checksum, data.
A `C0` inside data is written `DB DC`; a `DB` inside data is `DB DD`,
so the bootloader never confuses data with the end of the envelope.

### 1. MEM_BEGIN (0x05) — prepare IRAM, no code yet

```text
C0                    envelope start
00                    request from PC
05                    command MEM_BEGIN
10 00                 data length: 16 bytes
00 00 00 00           checksum: 0
28 00 00 00           total code coming: 40 bytes
01 00 00 00           blocks coming: 1
28 00 00 00           block size: 40
00 00 10 40           IRAM address 0x40100000 (low byte first)
C0                    envelope end
```

### 2. MEM_DATA (0x07) — here are the numbers

Header: length 40, block number 0, zero, zero.
Then the 40 bytes below, with a checksum: start from `0xEF`,
XOR every byte. The bootloader recomputes it; if it differs,
the envelope was damaged.

### 3. MEM_END (0x06) — execute

```js
await writer.write(new Uint8Array([
  0xC0,                    // envelope start
  0x00,                    // request from PC
  0x06,                    // command MEM_END
  0x08, 0x00,              // data length: 8 bytes
  0x00, 0x00, 0x00, 0x00,  // checksum: 0
  0x00, 0x00, 0x00, 0x00,  // 0 = execute now
  0x0C, 0x00, 0x10, 0x40,  // entry point 0x4010000C
  0xC0                     // envelope end
]));
```

Before the envelopes: reset into the ROM bootloader.
DTR/RTS move GPIO0 and RESET through two transistors on the Wemos,
like holding FLASH while pressing RESET. Then a SYNC envelope
(command `0x08`, data `07 07 12 20` + 32 times `55`) asks
"bootloader, are you there?" and the chip answers.

## The 40 numbers: opcode table

| Address | Opcode bytes | Assembly | Meaning |
|---|---|---|---|
| 0x40100000 | `10 03 00 60` | `.word 0x60000310` | GPIO_ENABLE_W1TS register address |
| 0x40100004 | `04 03 00 60` | `.word 0x60000304` | GPIO_OUT_W1TS register address |
| 0x40100008 | `14 09 00 60` | `.word 0x60000914` | WDT_FEED watchdog register address |
| 0x4010000C | `21 FD FF` | `l32r a2, [0x40100000]` | entry: load ENABLE address |
| 0x4010000F | `42 A0 20` | `movi a4, 32` | mask 32 = switch 5 |
| 0x40100012 | `49 02` | `s32i.n a4, a2, 0` | D3 becomes an output |
| 0x40100014 | `21 FC FF` | `l32r a2, [0x40100004]` | load GPIO_OUT_W1TS address |
| 0x40100017 | `49 02` | `s32i.n a4, a2, 0` | write 32: current to D3, LED ON |
| 0x40100019 | `62 A0 73` | `movi a6, 0x73` | watchdog magic key |
| 0x4010001C | `21 FB FF` | `loop: l32r a2, [0x40100008]` | load WDT_FEED address |
| 0x4010001F | `69 02` | `s32i.n a6, a2, 0` | feed watchdog: I am alive |
| 0x40100021 | `06 FD FF` | `j loop` | repeat forever |
| 0x40100024 | `00 00 00 00` | `.word 0` | padding, do not remove |

First 12 bytes are register addresses stored at the start of the code,
because a 32-bit address does not fit in a short instruction.
`l32r` loads an address from IRAM into a temporary register (`a2`).
`movi` puts a small number into a temporary register (`a4`).
`s32i.n` writes that number into the register drawer `a2` points to.

Think of the MCU as an electrician's panel: many drawers, each drawer
has 32 switches and answers for one function (GPIO, watchdog, timer...).
Those drawers are called registers. Closing switch 5 in the ENABLE
drawer makes D3 an output. Closing switch 5 in the OUT drawer gives
current to D3.

## Masks: one number, one switch

```text
GPIO0  bit 0   mask 1     0x01
GPIO1  bit 1   mask 2     0x02
GPIO2  bit 2   mask 4     0x04
GPIO3  bit 3   mask 8     0x08
GPIO4  bit 4   mask 16    0x10    D4
GPIO5  bit 5   mask 32    0x20    D3
GPIO12 bit 12  mask 4096  0x1000  D6
GPIO13 bit 13  mask 8192  0x2000  D7
GPIO14 bit 14  mask 16384 0x4000  D5
```

Each switch is worth double the previous one. Registers are 32 bits
because that is the processor drawer size, but ESP8266 has only
16 normal GPIO pins (GPIO0–GPIO15); bits 16–31 are empty.
GPIO16 is a special RTC pin with its own registers.

Useful pins without trouble: GPIO4, GPIO5, GPIO12, GPIO13, GPIO14.
GPIO6–GPIO11 belong to the internal flash, do not touch them.
GPIO1/GPIO3 are USB serial. GPIO0, GPIO2, GPIO15 decide boot at reset.

### Experiments in the table

- `42 A0 20` -> `42 A0 10`: mask 32 -> 16, switch 5 -> 4,
  LED moves from D3 to D4.
- `42 A0 30`: mask 48 = 32 + 16, switches 5 and 4 together,
  **both LEDs on**. Masks add.
- Row `0x40100004`: `04 03 00 60` (W1TS, set bit, LED ON) ->
  `08 03 00 60` (W1TC, clear bit, LED OFF).
  W1TS/W1TC change only the bits you write; other pins stay untouched.
  Writing directly to GPIO_OUT (`0x60000300`) rewrites every pin at
  once: writing 32 clears GPIO2, and the onboard LED (active low)
  turns on. That surprise is part of the lesson.
- Masks above 2047 do not fit in `movi`: store the number as a
  `.word` at the start of the code and load it with `l32r`,
  like the register addresses.

## JavaScript, explained

The whole program is one HTML file, no CSS, no libraries.
The variable with the code is only numbers:

```js
const pezzo = new Uint8Array([
  0x10,0x03,0x00,0x60,  // .word 0x60000310 GPIO_ENABLE_W1TS
  0x04,0x03,0x00,0x60,  // .word 0x60000304 GPIO_OUT_W1TS
  0x14,0x09,0x00,0x60,  // .word 0x60000914 WDT_FEED
  0x21,0xFD,0xFF,       // entry: l32r a2,[0x40100000]
  0x42,0xA0,0x20,       // movi a4,32 switch 5
  0x49,0x02,            // s32i.n a4,a2,0 D3 output
  0x21,0xFC,0xFF,       // l32r a2,[0x40100004]
  0x49,0x02,            // s32i.n a4,a2,0 current to D3
  0x62,0xA0,0x73,       // movi a6,0x73
  0x21,0xFB,0xFF,       // loop: l32r a2,[0x40100008]
  0x69,0x02,            // s32i.n a6,a2,0 watchdog alive
  0x06,0xFD,0xFF,       // j loop
  0x00,0x00,0x00,0x00   // padding to 40 bytes
]);
```

In the page, the opcode table is editable: JavaScript reads the
hex bytes from the table cells, recomputes the checksum, and builds
the MEM_DATA envelope. The other envelopes are written byte by byte
in the code, with comments, so nothing is hidden inside a helper.

IRAM is simpler than flash: MEM_BEGIN prepares, MEM_DATA sends,
MEM_END executes. If you make a mistake, restart and it is gone.
Writing flash needs erase, block checksums and a valid image header,
and a mistake can leave the board unable to boot until rewritten.
For learning, IRAM is the perfect shortcut: few bytes, immediate
effect, zero permanent risk. It is a simple shortcut used only to
simplify, for educational purposes.

## Why

The internet is full of minimalist philosophy and very little naked
practice: browser -> visible bytes -> IRAM -> register -> pin -> LED.
You never really know how a microcontroller works deep inside if you
have never written a bit in a register or set a pin high with your
own hands. This lab is that missing piece, small enough to read
in one sitting and real enough to light a real LED.

Next step: the same switch, toggling in rhythm, is a STEP signal.
That turns a NEMA motor through an A4988 driver.

## License

MIT. Use it, teach with it, change the numbers.

## Chronology of changes

- 2026-12-21: ESP-WebFlasher shown; GPIO2+GPIO14 table corrected byte by byte, [UNTESTED].
- 2026-12-21: D3/GPIO5 blink corrected, `movi a4,32` = `42 A0 20`, tested on Wemos.
- 2026-12-21: Arduino blink `.bin` for GPIO5 built and confirmed working.
- 2026-12-21: WeMos D1 pin names clarified: D3=GPIO5, D4=GPIO4, D2=GPIO16, D8=GPIO15.
- 2026-12-21: D2/GPIO16 and D8/GPIO15 tables prepared, [UNTESTED].
- 2026-12-22: NEMA motor video; LED blink signal becomes STEP, motor turns.
- 2026-12-23: flash `.bin` writing compared with IRAM: FLASH_BEGIN/DATA/END vs MEM_BEGIN/DATA/END.
- 2026-12-23: didactic HTML with only visible bytes; `pezzo` variable with only numbers.
- 2026-12-23: direct GPIO_OUT lit the onboard LED; changed to GPIO_OUT_W1TS `0x60000304`.
- 2026-12-23: editable opcode table, checksum recomputed, serial port reused, no LED OFF button.
- 2026-12-23: SYNC with reply read restored; LED D3, D4 and both tested with masks 20/10/30.
- 2026-12-23: English README and page; GitHub repo ESP8266-IRAM-LED-Byte-Lab published by Costel.
- 2026-12-23: English LED video piece by piece, final cut, SRT, YouTube texts, vertical thumbnail.
- 2026-12-23 evening: separate `uploader.js`, SEO/AI header, complete tutorial under index, 10-line autoscroll log div, “Port already open” message, boot-byte filter before SYNC reply `C0 01 08`.

