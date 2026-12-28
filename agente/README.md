<div align="center">

# IRAM Register Agent

### Test an ESP board without touching its flash

**Browser → WebSerial → ASM agent in IRAM → real register switches → pin → LED**

ESP8266 · ESP32 / MKS-DLC32 · WebSerial · ASM · Registers · Bits

</div>

---

This small browser page installs a tiny ASM agent in the chip's live IRAM memory. The agent stays there and answers simple serial commands, so you can read and write real 32-bit registers again and again without resetting the board for every operation.

At reset, the agent disappears. The firmware already stored in flash is not changed.

## Why

Registers are the bricks of everything. A register can hold a number, or each of its switches can control a different function or pin.

This page makes that visible:

```text
checkbox -> switch -> pin -> LED on
```

You can open the drawer, look at its 32 switches, change one switch, and watch the pin respond.

## Supported chips

- **ESP8266** — example pin GPIO5 / D3
- **ESP32 / MKS-DLC32** — example pin GPIO4 / SCL

WebSerial is required, so use a browser that supports it, such as Chrome or Edge on desktop.

## How to use it

1. Connect the board by USB.
2. Select **ESP8266** or **ESP32 / MKS-DLC32**.
3. Click **Install agent IRAM** and choose the serial port.
4. Click **Read ENABLE, OUT and IOMUX** before changing anything.
5. Change one checkbox at a time.

A checked box means switch **1**. An empty box means switch **0**. Every change immediately writes the complete 32-bit register value, so reading first is important: otherwise you may clear bits you had not seen.

## The three pin drawers

| Drawer | What it does | Simple image |
| --- | --- | --- |
| **IOMUX** | Chooses the pin's job, opens or closes its ear, controls pull-up/pull-down, and sets electrical drive strength | The pin's job |
| **ENABLE** | Bit 1 makes the pin an output; bit 0 stops it from driving | The pin's mouth |
| **OUT** | Says what must come out: 1 for high, 0 for low | The word the pin says |

The page includes legends for ENABLE, OUT, and the selected IOMUX pin. It also includes a visual explanation that starts with everyday machines, binary boxes, drawers, and switches before introducing the words **register**, **bit**, and **ASM**.

## Custom register

The custom-register mode can read and write another 32-bit address. The address must be a multiple of 4, and the register must be read before its checkboxes become active.

> [!WARNING]
> A custom register has no legend in this page. A wrong write can freeze or damage the chip, turn on unexpected outputs, or start motors, relays, heaters, and other connected parts. On heavy machinery, direct register control can destroy the machine and cause fatal accidents. Experiment only with awareness and without dangerous loads connected.

## How it works

The browser resets the board into the ROM bootloader and sends:

1. **SYNC** — handshake with the ROM
2. **MEM_BEGIN** — prepare space in IRAM
3. **MEM_DATA** — send the ASM agent bytes
4. **MEM_END** — jump to the agent entry point

After that, the ROM bootloader no longer answers. The resident ASM agent watches the UART, feeds the watchdog, and waits for two commands:

```text
R + address          read 32 bits, return 4 bytes
W + address + value  write a 32-bit value
```

Addresses and values are little-endian.

| Chip | IRAM | Entry | Serial baud |
| --- | ---: | ---: | ---: |
| ESP8266 | `0x40100000` | `0x4010000C` | 74880 |
| ESP32 | `0x40080000` | `0x40080014` | 115200 |

## Register addresses used by the page

| Register | ESP8266 | ESP32 |
| --- | ---: | ---: |
| ENABLE | `0x6000030C` | `0x3FF44020` |
| OUT | `0x60000300` | `0x3FF44004` |
| IOMUX example pin | `0x60000840` (GPIO5) | `0x3FF49048` (GPIO4) |

## Files

- `index.html` — the page
- `uploader.js` — WebSerial communication, ASM agent bytes, register checkboxes, legends, and explanation

---

## Status

The resident-agent mechanism was tested on ESP8266 hardware. Treat new boards, pins, and custom registers as experiments: read first, change one bit at a time, and keep dangerous loads disconnected.
