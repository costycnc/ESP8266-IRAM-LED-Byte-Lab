; ESP8266 libphy bit da provare
; Regola: leggi originale, cambia un bit/campo, osserva, ripristina. Timeout breve. Niente TX continuo.
; 
; Registro     Bit/campo        Origine ASM                         Prova sicura                         Osservare
; 0x60000594   bit1 start       PbusCmd                             solo con selettore noto, timeout      PbusStat bit31 busy->0
; 0x600005a0   bit31 busy       PbusStat                            sola lettura                         1 occupato, 0 libero
; 0x60009b08   bit27 RxStop     RxCtrl 0x08000000                   set, poi clear, ripristina           RX si ferma/riparte
; 0x600005c8   bit20-23         RetuneControl mask 0x00f00000       salva, cambia campo, ripristina      frequenza/retune
; 0x60009b14   bit13-14 0x6000  rom_chip_50_set_channel             leggi prima/dopo cambio canale       cambia con canale
; 0x60009b14   bit17-31 campo   valore tabella <<17                 leggi canali 1,6,11                  campo segue tabella
; 0x600098a0   bit20-29 campo   calcolo float <<20                  leggi canali 1,6,11                  campo frequenza
; 0x600098a0   bit30-31         conserva 0xc0000000                 sola lettura prima                   non toccare finche ignoto
; 0x60000504-0x60000560 bit13 campo low_power_set field<<13         leggi prima/dopo low power           campo cambia insieme
; 0x60000710   ignoto           rom_pbus_xpd_tx_on__low_gain        sola lettura, poi un bit con restore TX gain/power, calore
; 0x60009b4c   ignoto           phy_close_rf                        leggi prima/dopo close/open RF       bit RF off/on
; 0x60009820   ignoto           phy_after_init_enrx                 leggi prima/dopo enable RX           bit RX enable
; 0x60009824   ignoto           ram_start_noisefloor                leggi prima/dopo noisefloor          misura rumore
; 0x60009c28   ignoto           rom_chip_v5_enable_cca              leggi prima/dopo CCA                 canale libero/occupato
; 
; Metodo prova:
; 1. Firmware principale chiama opcode con call0.
; 2. Opcode legge registro, salva originale in RAM.
; 3. Cambia solo bit/campo indicato.
; 4. ret subito, programma principale fa yield.
; 5. Osserva seriale/RX/TX/canale/calore.
; 6. Ripristina originale.
; 7. Segna risultato: nessun effetto, effetto, blocco, reset.
