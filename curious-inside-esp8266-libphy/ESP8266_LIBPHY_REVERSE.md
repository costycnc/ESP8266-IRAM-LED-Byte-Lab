# ESP8266 libphy reverse engineering: first register map

Date: 2026-12-23

This is a didactic reverse-engineering note. It is not official Espressif documentation.

Goal: understand the mechanism under the WiFi libraries, in the same spirit as the ESP8266 IRAM LED Byte Lab: visible numbers, registers, pins, no black box if possible.

## Library studied

Public library:

```text
ESP8266_RTOS_SDK/components/esp8266/lib/libphy.a
```

Size: about 260 KB.

Objects inside:

```text
phy.o
phy_chip_v5_ana_romfunc.o
phy_chip_v5_cal_romfunc.o
phy_chip_v5_romfunc.o
phy_chip_v6_ana.o
phy_chip_v6.o
phy_chip_v6_cal.o
phy_chip_v6_unused.o
phy_fpga_v6.o
phy_sleep.o
rtc_clock.o
```

## Small functions found in phy_chip_v6_ana.o

```text
check_data_flag          0x15 bytes
ram_chip_v6_rx_init      0x2c bytes
chip_v6_set_chan_wakeup  0x41 bytes
low_power_set            0x46 bytes
wait_rfpll_cal_end       0x50 bytes
ram_rfpll_reset          0x5b bytes
chip_v6_set_chan_offset  0x60 bytes
set_txcap_reg            0x6a bytes
ram_pbus_set_rxgain      0xcc bytes
chip_v6_set_chan         0xf8 bytes
```

## MMIO literal addresses found

The library contains literal addresses in the `0x600xxxxx` range. These are the same kind of literal-pool addresses used in the LED Byte Lab, for example `.word 0x60000304` for GPIO_OUT_W1TS.

First scan, to verify one by one:

```text
phy_chip_v6_ana.o: 73 occurrences, about 33 unique
phy_chip_v6.o:     222 occurrences, about 122 unique
phy_chip_v6_cal.o: 67 occurrences, about 41 unique
```

Example register zones:

```text
0x600005xx
0x600007xx
0x60000dxx
0x600098xx
0x600099xx
0x60009axx
0x60009bxx
```

Warning: some values can be false positives from unaligned bytes. Every address must be verified in disassembly before calling it a real register.

## Registers already seen in public reverse work

These addresses also appear in public ESP8266 PHY/RF reverse-engineering work:

```cpp
PbusCmd        = 0x60000594
PbusStat       = 0x600005A0
RxCtrl         = 0x60009B08
RetuneControl  = 0x600005C8
RetuneMask     = 0x00F00000
```

Meaning, from observed use:

```text
PbusCmd 0x60000594
  Internal PHY bus command. Selector bits and start bit are written here.

PbusStat 0x600005A0
  Internal PHY bus status. Bit 31 is used as busy flag.

RxCtrl 0x60009B08
  Receive control. Bit 0x08000000 is used to stop RX.

RetuneControl 0x600005C8
  Frequency retune control. Mask 0x00F00000 is saved and restored.
```

These are not normal WiFi user registers. They are internal radio/PHY levers.

## Why this matters

WiFi protocols are mostly software written in C and compiled into binary libraries. The chip contains radio hardware for 2.4 GHz, but packet logic, calibration, channel control, RX/TX state and PHY setup are code.

Binary libraries still contain machine bytes. A disassembler can turn those bytes back into Xtensa instructions. Literal-pool addresses show which registers the code touches, like in the LED example:

```text
l32r a2, [literal]   ; load register address
movi a4, 32          ; load value / bit mask
s32i.n a4, a2, 0     ; write value to register
```

The radio library is much larger, but the mechanism is the same: numbers, registers, bits.

## Next steps

1. Disassemble one small function completely, for example `low_power_set` or `set_txcap_reg`.
2. Mark every literal address as verified, false positive, or unknown.
3. For each verified register, write: address, function, bits observed, value written, source function.
4. Test only safe read-only observations first. Do not transmit continuously, do not heat the chip, do not disturb other radio users.

## Safety

Radio experiments can create non-standard signals and heat. Use low power, short tests, shielded setup when possible, and respect local radio rules.

## Status

First map only. Not complete, not official, not a WiFi driver.
