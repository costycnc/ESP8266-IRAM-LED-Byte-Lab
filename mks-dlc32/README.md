# Xtensa IRAM LED - only bytes

Minimal browser page: visible Xtensa bytes, WebSerial, ROM bootloader, IRAM, GPIO register, LED.

## Chips

- ESP8266: IRAM `0x40100000`, entry `0x4010000C`, GPIO5/D3 mask `32`.
- ESP32 / MKS-DLC32: IRAM `0x40080000`, entry `0x40080014`, GPIO4/SCL mask `16`.


<img width="900" height="1600" alt="esp8266" src="https://github.com/user-attachments/assets/52adb0c1-6433-4401-81ae-1e5513c97371" />

<img width="900" height="1600" alt="mks-dlc32" src="https://github.com/user-attachments/assets/d1e75f96-70b5-4e09-9d1e-a535fe3f2a18" />



## Mechanism

1. Reset into ROM bootloader.
2. Send SYNC repeatedly until reply `C0 01 08...C0`; boot log before it is normal.
3. `MEM_BEGIN` prepares IRAM.
4. `MEM_DATA` sends visible bytes.
5. `MEM_END` jumps to entry.
6. Code writes GPIO ENABLE and OUT registers, then feeds watchdog in loop.

ESP32 GPIO4 FUNC default is already `0x100` (simple GPIO), verified by reading register on MKS-DLC32, so code does not rewrite FUNC4.

## Limits

- IRAM is volatile: reset loses the loaded code.
- After code starts, ROM bootloader no longer answers; reading registers then needs resident code listening on UART.
- ESP32 watchdog feed: unlock key `0x50D83AA1` to `0x3FF480A4`, feed bit31 to `0x3FF480A0`.

## Files

- `index.html`
- `uploader.js`
