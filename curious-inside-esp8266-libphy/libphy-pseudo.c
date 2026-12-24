// ESP8266 libphy pseudo-C reconstructed from disassembly
// Not original Espressif C. Logic only, for reading.

#include <stdint.h>
#define REG(a) (*(volatile uint32_t *)(a))

// low_power_set: verified from ASM
void low_power_set(uint8_t enable, uint8_t field, uint8_t target) {
    if (!enable) return;
    uint8_t old_target = chip6_sleep_params[92];
    int delta = target - old_target;
    for (uint32_t addr = 0x60000504; addr != 0x60000564; addr += 4) {
        uint32_t old = REG(addr);
        uint32_t kept = old & 0xfffe1f00;
        uint32_t low = (old - delta) & 0xff;
        REG(addr) = kept | ((uint32_t)field << 13) | low;
    }
    chip6_sleep_params[92] = target;
}

// phy_enable_agc / phy_disable_agc: function-pointer table, no direct register
void phy_enable_agc(void)  { esp_phyops[4](); } // offset 16
void phy_disable_agc(void) { esp_phyops[5](); } // offset 20
void phy_initialize_bb(void){ esp_phyops[6](); } // offset 24

// ram_ana_inf_gating_en: selector/field helper calls seen in ASM
// g_phyFuns helper, selector 119, fields 28 and 26, values 0/40/56/24

// ===== All functions skeleton from ASM =====

// phy_enable_agc  (obj/phy.o.dis)
//   calls/refs .bss.esp_phyops
void phy_enable_agc(void) { /* reconstruct from ASM */ }

// phy_disable_agc  (obj/phy.o.dis)
//   calls/refs .bss.esp_phyops
void phy_disable_agc(void) { /* reconstruct from ASM */ }

// phy_initialize_bb  (obj/phy.o.dis)
//   calls/refs .bss.esp_phyops
void phy_initialize_bb(void) { /* reconstruct from ASM */ }

// phy_init  (obj/phy.o.dis)
//   calls/refs .bss.esp_phyops
void phy_init(void) { /* reconstruct from ASM */ }

// rf_init  (obj/phy.o.dis)
//   calls/refs .bss.esp_phyops
void rf_init(void) { /* reconstruct from ASM */ }

// bb_init  (obj/phy.o.dis)
//   calls/refs .bss.esp_phyops
void bb_init(void) { /* reconstruct from ASM */ }

// RFChannelSel  (obj/phy.o.dis)
//   calls/refs .bss.esp_phyops
void RFChannelSel(void) { /* reconstruct from ASM */ }

// phy_delete_channel  (obj/phy.o.dis)
//   calls/refs .bss.esp_phyops
void phy_delete_channel(void) { /* reconstruct from ASM */ }

// phy_set_sense  (obj/phy.o.dis)
//   calls/refs .bss.esp_phyops
//   calls/refs phy_init
void phy_set_sense(void) { /* reconstruct from ASM */ }

// register_phy_ops  (obj/phy.o.dis)
//   calls/refs phy_init
//   calls/refs .bss.esp_phyops
void register_phy_ops(void) { /* reconstruct from ASM */ }

// register_get_phy_addr  (obj/phy.o.dis)
//   calls/refs .bss.esp_phyops
void register_get_phy_addr(void) { /* reconstruct from ASM */ }

// phy_change_channel  (obj/phy.o.dis)
void phy_change_channel(void) { /* reconstruct from ASM */ }

// phy_get_mactime  (obj/phy.o.dis)
void phy_get_mactime(void) { /* reconstruct from ASM */ }

// rom_ana_inf_gating_en  (obj/phy_chip_v5_ana_romfunc.o.dis)
//   calls/refs g_phyFuns
//   calls/refs .rodata.CSWTCH$36
//   calls/refs .rodata
//   calls/refs ets_delay_us
void rom_ana_inf_gating_en(void) { /* reconstruct from ASM */ }

// rom_set_channel_freq  (obj/phy_chip_v5_ana_romfunc.o.dis)
//   REG 0x60009b14
//   REG 0x600098a0
//   calls/refs ets_delay_us
//   calls/refs g_phyFuns
//   calls/refs .rodata.CSWTCH$38
//   calls/refs .rodata.CSWTCH$39
//   calls/refs .rodata.CSWTCH$40
//   calls/refs __floatsidf
//   calls/refs __muldf3
//   calls/refs __adddf3
//   calls/refs __fixdfsi
void rom_set_channel_freq(void) { /* reconstruct from ASM */ }

// rom_chip_50_set_channel  (obj/phy_chip_v5_ana_romfunc.o.dis)
//   calls/refs ets_delay_us
//   calls/refs __floatsidf
//   calls/refs __muldf3
//   calls/refs __adddf3
//   calls/refs __fixdfsi
//   calls/refs g_phyFuns
void rom_chip_50_set_channel(void) { /* reconstruct from ASM */ }

// rom_chip_v5_rx_init  (obj/phy_chip_v5_ana_romfunc.o.dis)
//   calls/refs g_phyFuns
void rom_chip_v5_rx_init(void) { /* reconstruct from ASM */ }

// rom_chip_v5_tx_init  (obj/phy_chip_v5_ana_romfunc.o.dis)
//   REG 0x60000594
//   REG 0x60009b08
//   calls/refs g_phyFuns
//   calls/refs ets_delay_us
void rom_chip_v5_tx_init(void) { /* reconstruct from ASM */ }

// rom_pbus_debugmode  (obj/phy_chip_v5_ana_romfunc.o.dis)
//   calls/refs ets_delay_us
//   calls/refs g_phyFuns
void rom_pbus_debugmode(void) { /* reconstruct from ASM */ }

// rom_pbus_enter_debugmode  (obj/phy_chip_v5_ana_romfunc.o.dis)
//   calls/refs g_phyFuns
void rom_pbus_enter_debugmode(void) { /* reconstruct from ASM */ }

// rom_pbus_exit_debugmode  (obj/phy_chip_v5_ana_romfunc.o.dis)
//   REG 0x60000594
//   REG 0x600005a0
void rom_pbus_exit_debugmode(void) { /* reconstruct from ASM */ }

// rom_pbus_force_test  (obj/phy_chip_v5_ana_romfunc.o.dis)
//   calls/refs .rodata
//   calls/refs memcpy
//   calls/refs __udivsi3
//   calls/refs __umodsi3
void rom_pbus_force_test(void) { /* reconstruct from ASM */ }

// rom_pbus_rd  (obj/phy_chip_v5_ana_romfunc.o.dis)
//   calls/refs memcpy
//   calls/refs __udivsi3
//   calls/refs __umodsi3
//   calls/refs g_phyFuns
void rom_pbus_rd(void) { /* reconstruct from ASM */ }

// rom_pbus_set_rxgain  (obj/phy_chip_v5_ana_romfunc.o.dis)
//   calls/refs g_phyFuns
void rom_pbus_set_rxgain(void) { /* reconstruct from ASM */ }

// rom_pbus_set_txgain  (obj/phy_chip_v5_ana_romfunc.o.dis)
//   REG 0x60000594
//   REG 0x60009b08
//   calls/refs g_phyFuns
void rom_pbus_set_txgain(void) { /* reconstruct from ASM */ }

// rom_pbus_workmode  (obj/phy_chip_v5_ana_romfunc.o.dis)
//   calls/refs g_phyFuns
void rom_pbus_workmode(void) { /* reconstruct from ASM */ }

// rom_pbus_xpd_rx_off  (obj/phy_chip_v5_ana_romfunc.o.dis)
//   calls/refs g_phyFuns
void rom_pbus_xpd_rx_off(void) { /* reconstruct from ASM */ }

// rom_pbus_xpd_rx_on  (obj/phy_chip_v5_ana_romfunc.o.dis)
//   calls/refs g_phyFuns
void rom_pbus_xpd_rx_on(void) { /* reconstruct from ASM */ }

// rom_pbus_xpd_tx_off  (obj/phy_chip_v5_ana_romfunc.o.dis)
//   calls/refs g_phyFuns
void rom_pbus_xpd_tx_off(void) { /* reconstruct from ASM */ }

// rom_pbus_xpd_tx_on  (obj/phy_chip_v5_ana_romfunc.o.dis)
//   calls/refs g_phyFuns
void rom_pbus_xpd_tx_on(void) { /* reconstruct from ASM */ }

// rom_pbus_xpd_tx_on__low_gain  (obj/phy_chip_v5_ana_romfunc.o.dis)
//   REG 0x60000710
void rom_pbus_xpd_tx_on__low_gain(void) { /* reconstruct from ASM */ }

// rom_phy_reset_req  (obj/phy_chip_v5_ana_romfunc.o.dis)
//   calls/refs g_phyFuns
void rom_phy_reset_req(void) { /* reconstruct from ASM */ }

// rom_restart_cal  (obj/phy_chip_v5_ana_romfunc.o.dis)
//   calls/refs __floatunsidf
//   calls/refs __divdf3
//   calls/refs __truncdfsf2
//   calls/refs __extendsfdf2
//   calls/refs __subdf3
//   calls/refs __fixunssfsi
//   calls/refs __floatsisf
//   calls/refs __subsf3
//   calls/refs __mulsf3
void rom_restart_cal(void) { /* reconstruct from ASM */ }

// rom_rfpll_set_freq  (obj/phy_chip_v5_ana_romfunc.o.dis)
//   calls/refs __floatunsidf
//   calls/refs __divdf3
//   calls/refs __truncdfsf2
//   calls/refs __extendsfdf2
//   calls/refs __subdf3
//   calls/refs __fixunssfsi
//   calls/refs __floatsisf
//   calls/refs __subsf3
//   calls/refs __mulsf3
//   calls/refs wakeup_rf_flag
//   calls/refs phy_interrup_flag
//   calls/refs .rodata.str1.1
void rom_rfpll_set_freq(void) { /* reconstruct from ASM */ }

// rom_i2c_readReg  (obj/phy_chip_v5_ana_romfunc.o.dis)
//   calls/refs ets_printf
//   calls/refs vPortETSIntrLock
//   calls/refs vPortETSIntrUnlock
//   calls/refs g_phyFuns
void rom_i2c_readReg(void) { /* reconstruct from ASM */ }

// rom_i2c_readReg_Mask  (obj/phy_chip_v5_ana_romfunc.o.dis)
//   calls/refs wakeup_rf_flag
//   calls/refs phy_interrup_flag
//   calls/refs .rodata.str1.1
//   calls/refs ets_printf
//   calls/refs vPortETSIntrLock
//   calls/refs vPortETSIntrUnlock
void rom_i2c_readReg_Mask(void) { /* reconstruct from ASM */ }

// rom_i2c_writeReg  (obj/phy_chip_v5_ana_romfunc.o.dis)
//   calls/refs ets_printf
//   calls/refs vPortETSIntrLock
//   calls/refs vPortETSIntrUnlock
//   calls/refs g_phyFuns
void rom_i2c_writeReg(void) { /* reconstruct from ASM */ }

// rom_i2c_writeReg_Mask  (obj/phy_chip_v5_ana_romfunc.o.dis)
//   calls/refs g_phyFuns
void rom_i2c_writeReg_Mask(void) { /* reconstruct from ASM */ }

// rom_rfpll_reset  (obj/phy_chip_v5_ana_romfunc.o.dis)
//   calls/refs g_phyFuns
void rom_rfpll_reset(void) { /* reconstruct from ASM */ }

// rom_write_rfpll_sdm  (obj/phy_chip_v5_ana_romfunc.o.dis)
void rom_write_rfpll_sdm(void) { /* reconstruct from ASM */ }

// rom_cal_tos_v50  (obj/phy_chip_v5_cal_romfunc.o.dis)
//   calls/refs ets_delay_us
//   calls/refs g_phyFuns
//   calls/refs .rodata.str1.1
//   calls/refs .rodata.dco_gain_coarse$3688
//   calls/refs ets_printf
void rom_cal_tos_v50(void) { /* reconstruct from ASM */ }

// rom_pbus_dco___SA2  (obj/phy_chip_v5_cal_romfunc.o.dis)
//   calls/refs ets_delay_us
//   calls/refs ets_printf
//   calls/refs g_phyFuns
//   calls/refs .rodata.str1.1
void rom_pbus_dco___SA2(void) { /* reconstruct from ASM */ }

// rom_rfcal_pwrctrl  (obj/phy_chip_v5_cal_romfunc.o.dis)
//   calls/refs ets_delay_us
//   calls/refs ets_printf
//   calls/refs g_phyFuns
void rom_rfcal_pwrctrl(void) { /* reconstruct from ASM */ }

// rom_rfcal_rxiq  (obj/phy_chip_v5_cal_romfunc.o.dis)
//   calls/refs g_phyFuns
void rom_rfcal_rxiq(void) { /* reconstruct from ASM */ }

// rom_rfcal_rxiq_set_reg  (obj/phy_chip_v5_cal_romfunc.o.dis)
//   calls/refs g_phyFuns
//   calls/refs .rodata.str1.1
//   calls/refs ets_printf
void rom_rfcal_rxiq_set_reg(void) { /* reconstruct from ASM */ }

// rom_rfcal_txcap  (obj/phy_chip_v5_cal_romfunc.o.dis)
//   REG 0x60009a28
//   REG 0x6000983c
//   REG 0x60009864
//   REG 0x60009860
//   calls/refs ets_printf
//   calls/refs g_phyFuns
//   calls/refs .rodata.str1.1
//   calls/refs txiq_cover
void rom_rfcal_txcap(void) { /* reconstruct from ASM */ }

// rom_rfcal_txiq  (obj/phy_chip_v5_cal_romfunc.o.dis)
//   calls/refs ets_printf
//   calls/refs txiq_cover
void rom_rfcal_txiq(void) { /* reconstruct from ASM */ }

// rom_rfcal_txiq_cover  (obj/phy_chip_v5_cal_romfunc.o.dis)
//   calls/refs g_phyFuns
void rom_rfcal_txiq_cover(void) { /* reconstruct from ASM */ }

// rom_rfcal_txiq_set_reg  (obj/phy_chip_v5_cal_romfunc.o.dis)
//   calls/refs g_phyFuns
void rom_rfcal_txiq_set_reg(void) { /* reconstruct from ASM */ }

// rom_rxiq_cover_mg_mp  (obj/phy_chip_v5_cal_romfunc.o.dis)
//   calls/refs .rodata.str1.1
//   calls/refs g_phyFuns
//   calls/refs ets_printf
void rom_rxiq_cover_mg_mp(void) { /* reconstruct from ASM */ }

// rom_set_txbb_atten  (obj/phy_chip_v5_cal_romfunc.o.dis)
//   REG 0x60009860
//   calls/refs ets_printf
//   calls/refs g_phyFuns
void rom_set_txbb_atten(void) { /* reconstruct from ASM */ }

// rom_set_txiq_cal  (obj/phy_chip_v5_cal_romfunc.o.dis)
void rom_set_txiq_cal(void) { /* reconstruct from ASM */ }

// rom_abs_temp  (obj/phy_chip_v5_romfunc.o.dis)
//   REG 0x60009b00
void rom_abs_temp(void) { /* reconstruct from ASM */ }

// rom_chip_v5_disable_cca  (obj/phy_chip_v5_romfunc.o.dis)
//   REG 0x60009b00
void rom_chip_v5_disable_cca(void) { /* reconstruct from ASM */ }

// rom_chip_v5_enable_cca  (obj/phy_chip_v5_romfunc.o.dis)
//   REG 0x60009c28
//   REG 0x60009d24
void rom_chip_v5_enable_cca(void) { /* reconstruct from ASM */ }

// rom_chip_v5_sense_backoff  (obj/phy_chip_v5_romfunc.o.dis)
//   REG 0x600005dc
//   REG 0x600005e0
//   calls/refs g_phyFuns
//   calls/refs __divsi3
void rom_chip_v5_sense_backoff(void) { /* reconstruct from ASM */ }

// rom_dc_iq_est  (obj/phy_chip_v5_romfunc.o.dis)
//   calls/refs __divsi3
void rom_dc_iq_est(void) { /* reconstruct from ASM */ }

// rom_get_bb_atten  (obj/phy_chip_v5_romfunc.o.dis)
//   REG 0x60000580
//   REG 0x60000584
//   REG 0x60000588
//   REG 0x6000058c
//   REG 0x600005dc
//   REG 0x600005e0
//   REG 0x600005e4
void rom_get_bb_atten(void) { /* reconstruct from ASM */ }

// rom_get_corr_power  (obj/phy_chip_v5_romfunc.o.dis)
//   calls/refs g_phyFuns
void rom_get_corr_power(void) { /* reconstruct from ASM */ }

// rom_get_power_db  (obj/phy_chip_v5_romfunc.o.dis)
//   REG 0x6000057c
void rom_get_power_db(void) { /* reconstruct from ASM */ }

// rom_iq_est_disable  (obj/phy_chip_v5_romfunc.o.dis)
//   REG 0x6000057c
void rom_iq_est_disable(void) { /* reconstruct from ASM */ }

// rom_iq_est_enable  (obj/phy_chip_v5_romfunc.o.dis)
//   calls/refs g_phyFuns
void rom_iq_est_enable(void) { /* reconstruct from ASM */ }

// rom_set_txclk_en  (obj/phy_chip_v5_romfunc.o.dis)
//   calls/refs g_phyFuns
void rom_set_txclk_en(void) { /* reconstruct from ASM */ }

// rom_set_rxclk_en  (obj/phy_chip_v5_romfunc.o.dis)
//   REG 0x60000710
//   calls/refs g_phyFuns
void rom_set_rxclk_en(void) { /* reconstruct from ASM */ }

// rom_sar_init  (obj/phy_chip_v5_romfunc.o.dis)
//   calls/refs g_phyFuns
void rom_sar_init(void) { /* reconstruct from ASM */ }

// rom_set_ana_inf_tx_scale  (obj/phy_chip_v5_romfunc.o.dis)
//   calls/refs g_phyFuns
void rom_set_ana_inf_tx_scale(void) { /* reconstruct from ASM */ }

// rom_set_loopback_gain  (obj/phy_chip_v5_romfunc.o.dis)
//   REG 0x600005b8
//   REG 0x600005bc
//   REG 0x600005c4
//   calls/refs g_phyFuns
void rom_set_loopback_gain(void) { /* reconstruct from ASM */ }

// rom_stop_tx_tone  (obj/phy_chip_v5_romfunc.o.dis)
//   calls/refs g_phyFuns
//   calls/refs __divsi3
void rom_stop_tx_tone(void) { /* reconstruct from ASM */ }

// rom_txtone_linear_pwr  (obj/phy_chip_v5_romfunc.o.dis)
//   calls/refs __divsi3
//   calls/refs .rodata
//   calls/refs memcpy
void rom_txtone_linear_pwr(void) { /* reconstruct from ASM */ }

// rom_linear_to_db  (obj/phy_chip_v5_romfunc.o.dis)
//   REG 0x60000d5c
//   REG 0x60000d50
//   calls/refs memcpy
//   calls/refs g_phyFuns
void rom_linear_to_db(void) { /* reconstruct from ASM */ }

// rom_en_pwdet  (obj/phy_chip_v5_romfunc.o.dis)
//   calls/refs __divsi3
void rom_en_pwdet(void) { /* reconstruct from ASM */ }

// rom_mhz2ieee  (obj/phy_chip_v5_romfunc.o.dis)
//   REG 0x600005b8
//   REG 0x600005bc
//   REG 0x600005c4
//   calls/refs __divsi3
//   calls/refs g_phyFuns
void rom_mhz2ieee(void) { /* reconstruct from ASM */ }

// rom_start_tx_tone  (obj/phy_chip_v5_romfunc.o.dis)
//   REG 0x60000d50
//   REG 0x60000d80
//   calls/refs ets_delay_us
void rom_start_tx_tone(void) { /* reconstruct from ASM */ }

// rom_get_fm_sar_dout  (obj/phy_chip_v5_romfunc.o.dis)
//   REG 0x60009b64
//   calls/refs ets_delay_us
void rom_get_fm_sar_dout(void) { /* reconstruct from ASM */ }

// rom_get_noisefloor  (obj/phy_chip_v5_romfunc.o.dis)
//   REG 0x60000580
//   REG 0x6000058c
//   REG 0x60000588
//   REG 0x60000584
//   calls/refs __divdi3
void rom_get_noisefloor(void) { /* reconstruct from ASM */ }

// rom_rxiq_get_mis  (obj/phy_chip_v5_romfunc.o.dis)
//   REG 0x60009b64
//   REG 0x60009b60
//   calls/refs __divdi3
void rom_rxiq_get_mis(void) { /* reconstruct from ASM */ }

// rom_set_noise_floor  (obj/phy_chip_v5_romfunc.o.dis)
//   REG 0x60009b64
//   REG 0x60009b60
void rom_set_noise_floor(void) { /* reconstruct from ASM */ }

// rom_start_noisefloor  (obj/phy_chip_v5_romfunc.o.dis)
void rom_start_noisefloor(void) { /* reconstruct from ASM */ }

// rom_tx_mac_disable  (obj/phy_chip_v5_romfunc.o.dis)
void rom_tx_mac_disable(void) { /* reconstruct from ASM */ }

// rom_tx_mac_enable  (obj/phy_chip_v5_romfunc.o.dis)
//   calls/refs g_phyFuns
void rom_tx_mac_enable(void) { /* reconstruct from ASM */ }

// phy_get_romfuncs  (obj/phy_chip_v5_romfunc.o.dis)
void phy_get_romfuncs(void) { /* reconstruct from ASM */ }

// chip_v6_set_chanfreq  (obj/phy_chip_v6.o.dis)
//   REG 0x600098a0
//   calls/refs chip_v6_set_chan
//   calls/refs chip6_phy_init_ctrl
//   calls/refs g_phyFuns
//   calls/refs __divsi3
//   calls/refs __modsi3
//   calls/refs __floatsisf
//   calls/refs __floatunsisf
//   calls/refs __divsf3
//   calls/refs __mulsf3
//   calls/refs __fixsfsi
//   calls/refs __floatsidf
//   calls/refs __muldf3
void chip_v6_set_chanfreq(void) { /* reconstruct from ASM */ }

// phy_dig_spur_set  (obj/phy_chip_v6.o.dis)
//   calls/refs __divsi3
//   calls/refs __modsi3
//   calls/refs __floatsisf
//   calls/refs __floatunsisf
//   calls/refs __divsf3
//   calls/refs __mulsf3
//   calls/refs __fixsfsi
//   calls/refs __floatsidf
//   calls/refs __muldf3
//   calls/refs __divdf3
//   calls/refs __fixdfsi
void phy_dig_spur_set(void) { /* reconstruct from ASM */ }

// phy_get_romfunc_addr  (obj/phy_chip_v6.o.dis)
void phy_get_romfunc_addr(void) { /* reconstruct from ASM */ }

// app_test_code  (obj/phy_chip_v6.o.dis)
void app_test_code(void) { /* reconstruct from ASM */ }

// ram_tx_mac_enable  (obj/phy_chip_v6.o.dis)
void ram_tx_mac_enable(void) { /* reconstruct from ASM */ }

// ram_tx_mac_disable  (obj/phy_chip_v6.o.dis)
//   REG 0x60001000
void ram_tx_mac_disable(void) { /* reconstruct from ASM */ }

// rtc_mem_backup  (obj/phy_chip_v6.o.dis)
//   REG 0x60001000
void rtc_mem_backup(void) { /* reconstruct from ASM */ }

// rtc_mem_recovery  (obj/phy_chip_v6.o.dis)
//   calls/refs g_phyFuns
void rtc_mem_recovery(void) { /* reconstruct from ASM */ }

// set_cal_rxdc  (obj/phy_chip_v6.o.dis)
//   REG 0x60000590
//   REG 0x600005e4
//   calls/refs g_phyFuns
//   calls/refs .rodata.CSWTCH$272
//   calls/refs .rodata.CSWTCH$273
//   calls/refs .rodata.str1.1
//   calls/refs rxiq_compute_num
//   calls/refs set_cal_rxdc
//   calls/refs ets_printf
//   calls/refs ram_rfcal_rxiq
void set_cal_rxdc(void) { /* reconstruct from ASM */ }

// set_rx_gain_cal_iq  (obj/phy_chip_v6.o.dis)
//   calls/refs set_cal_rxdc
//   calls/refs ets_printf
//   calls/refs ram_rfcal_rxiq
//   calls/refs .rodata
//   calls/refs .rodata.str1.1
//   calls/refs memcpy
//   calls/refs __modsi3
//   calls/refs __divsi3
void set_rx_gain_cal_iq(void) { /* reconstruct from ASM */ }

// gen_rx_gain_table  (obj/phy_chip_v6.o.dis)
//   calls/refs memcpy
//   calls/refs __modsi3
//   calls/refs __divsi3
//   calls/refs ets_printf
//   calls/refs g_phyFuns
void gen_rx_gain_table(void) { /* reconstruct from ASM */ }

// pbus_set_rxbbgain  (obj/phy_chip_v6.o.dis)
//   REG 0x600005c8
//   REG 0x60009a68
//   calls/refs __modsi3
//   calls/refs rx_table_renew_en
//   calls/refs g_phyFuns
//   calls/refs ram_pbus_set_rxgain
//   calls/refs set_rx_gain_cal_iq
void pbus_set_rxbbgain(void) { /* reconstruct from ASM */ }

// set_rx_gain_testchip_50  (obj/phy_chip_v6.o.dis)
//   REG 0x60009b60
//   calls/refs ram_pbus_set_rxgain
//   calls/refs set_rx_gain_cal_iq
//   calls/refs g_phyFuns
//   calls/refs ets_delay_us
void set_rx_gain_testchip_50(void) { /* reconstruct from ASM */ }

// do_noisefloor  (obj/phy_chip_v6.o.dis)
//   REG 0x60009b08
//   REG 0x60009b60
//   REG 0x60009a2c
//   calls/refs ets_delay_us
void do_noisefloor(void) { /* reconstruct from ASM */ }

// start_dig_rx  (obj/phy_chip_v6.o.dis)
//   REG 0x60009a2c
//   REG 0x60009b08
void start_dig_rx(void) { /* reconstruct from ASM */ }

// stop_dig_rx  (obj/phy_chip_v6.o.dis)
//   calls/refs .rodata.CSWTCH$281
//   calls/refs chip6_sleep_params
//   calls/refs g_phyFuns
//   calls/refs tx_rf_ana_gain
//   calls/refs phy_freq_offset
//   calls/refs chip6_phy_init_ctrl
//   calls/refs rfcal_bb_atten_init
//   calls/refs ram_pbus_xpd_tx_on
//   calls/refs set_txdc_pbus
//   calls/refs chip_60_set_channel
//   calls/refs ram_rfcal_pwrctrl
//   calls/refs ram_rfcal_txcap
void stop_dig_rx(void) { /* reconstruct from ASM */ }

// tx_cap_init  (obj/phy_chip_v6.o.dis)
//   calls/refs ram_pbus_xpd_tx_on
//   calls/refs set_txdc_pbus
//   calls/refs chip_60_set_channel
//   calls/refs ram_rfcal_pwrctrl
//   calls/refs ram_rfcal_txcap
//   calls/refs set_txcap_reg
void tx_cap_init(void) { /* reconstruct from ASM */ }

// target_power_add_backoff  (obj/phy_chip_v6.o.dis)
//   REG 0x600005fc
//   calls/refs chip6_sleep_params
//   calls/refs phy_freq_offset
//   calls/refs chip6_phy_init_ctrl
//   calls/refs do_pwctrl_flag
//   calls/refs .rodata.CSWTCH$284
//   calls/refs rfcal_bb_atten_init
//   calls/refs txbk_dpdby_flag
//   calls/refs chip_60_set_channel
//   calls/refs set_txcap_reg
//   calls/refs cal_rf_ana_gain
//   calls/refs tx_pwr_backoff
//   calls/refs target_power_add_backoff
void target_power_add_backoff(void) { /* reconstruct from ASM */ }

// tx_pwctrl_init_cal  (obj/phy_chip_v6.o.dis)
//   calls/refs chip_60_set_channel
//   calls/refs set_txcap_reg
//   calls/refs cal_rf_ana_gain
//   calls/refs tx_pwr_backoff
//   calls/refs target_power_add_backoff
//   calls/refs ram_rfcal_pwrctrl
//   calls/refs chip6_sleep_params
//   calls/refs g_phyFuns
//   calls/refs phy_txpwr_diff_flash
//   calls/refs get_rf_gain_qdb
void tx_pwctrl_init_cal(void) { /* reconstruct from ASM */ }

// check_tx_pwr_cal  (obj/phy_chip_v6.o.dis)
//   REG 0x60009b64
//   calls/refs get_rf_gain_qdb
void check_tx_pwr_cal(void) { /* reconstruct from ASM */ }

// ram_get_noisefloor  (obj/phy_chip_v6.o.dis)
//   calls/refs g_phyFuns
void ram_get_noisefloor(void) { /* reconstruct from ASM */ }

// get_noisefloor_sat  (obj/phy_chip_v6.o.dis)
//   REG 0x60009b60
//   REG 0x60009b64
void get_noisefloor_sat(void) { /* reconstruct from ASM */ }

// ram_set_noise_floor  (obj/phy_chip_v6.o.dis)
//   REG 0x60009b60
//   REG 0x60009b64
void ram_set_noise_floor(void) { /* reconstruct from ASM */ }

// ram_start_noisefloor  (obj/phy_chip_v6.o.dis)
//   REG 0x60009824
void ram_start_noisefloor(void) { /* reconstruct from ASM */ }

// read_hw_noisefloor  (obj/phy_chip_v6.o.dis)
//   REG 0x60009b64
//   REG 0x60009b60
//   calls/refs g_phyFuns
//   calls/refs .bss.loop_time_limit$3984
//   calls/refs chip6_sleep_params
//   calls/refs sw_scan_mode
//   calls/refs rtc_mem_backup
void read_hw_noisefloor(void) { /* reconstruct from ASM */ }

// noise_check_loop  (obj/phy_chip_v6.o.dis)
//   REG 0x60009a34
//   REG 0x60009b60
//   REG 0x60009a2c
//   REG 0x60009d20
//   REG 0x60009d40
//   calls/refs rtc_mem_backup
//   calls/refs g_phyFuns
//   calls/refs chip6_sleep_params
//   calls/refs noise_array
//   calls/refs chip_v6_set_chan
//   calls/refs do_noisefloor
//   calls/refs get_noisefloor_sat
void noise_check_loop(void) { /* reconstruct from ASM */ }

// noise_init  (obj/phy_chip_v6.o.dis)
//   REG 0x60009b60
//   calls/refs chip_v6_set_chan
//   calls/refs do_noisefloor
//   calls/refs get_noisefloor_sat
//   calls/refs .rodata.str1.1
//   calls/refs g_phyFuns
//   calls/refs ets_printf
//   calls/refs ets_delay_us
void noise_init(void) { /* reconstruct from ASM */ }

// sdt_on_noise_start  (obj/phy_chip_v6.o.dis)
//   REG 0x60009d68
//   REG 0x60009a34
//   calls/refs ets_printf
//   calls/refs ets_delay_us
//   calls/refs chip6_phy_init_ctrl
//   calls/refs __divsi3
void sdt_on_noise_start(void) { /* reconstruct from ASM */ }

// chip_v6_set_chan_rx_cmp  (obj/phy_chip_v6.o.dis)
//   REG 0x600098d4
//   REG 0x6000989c
//   REG 0x600099b0
//   REG 0x60009884
//   REG 0x6000988c
//   REG 0x60009888
//   REG 0x60009d0c
//   REG 0x60009d08
//   REG 0x600099bc
//   REG 0x600099b8
//   REG 0x600099ac
//   REG 0x600099a8
//   calls/refs __divsi3
//   calls/refs __modsi3
void chip_v6_set_chan_rx_cmp(void) { /* reconstruct from ASM */ }

// phy_dig_spur_prot  (obj/phy_chip_v6.o.dis)
//   REG 0x60000590
//   calls/refs __divsi3
//   calls/refs __modsi3
//   calls/refs chip6_sleep_params
//   calls/refs chip_v6_set_chan_rx_cmp
void phy_dig_spur_prot(void) { /* reconstruct from ASM */ }

// chip_v6_rxmax_ext_dig  (obj/phy_chip_v6.o.dis)
//   calls/refs chip_v6_set_chan_rx_cmp
//   calls/refs chip_v6_rxmax_ext_ana
//   calls/refs chip_v6_rxmax_ext_dig
void chip_v6_rxmax_ext_dig(void) { /* reconstruct from ASM */ }

// chip_v6_rxmax_ext  (obj/phy_chip_v6.o.dis)
//   calls/refs chip_v6_rxmax_ext_ana
//   calls/refs chip_v6_rxmax_ext_dig
//   calls/refs uart_tx_flush
//   calls/refs ets_delay_us
void chip_v6_rxmax_ext(void) { /* reconstruct from ASM */ }

// uart_wait_idle  (obj/phy_chip_v6.o.dis)
//   REG 0x60000598
//   REG 0x6000059c
//   REG 0x60000594
//   REG 0x600005a0
//   REG 0x600005c8
//   calls/refs uart_tx_flush
//   calls/refs ets_delay_us
void uart_wait_idle(void) { /* reconstruct from ASM */ }

// phy_pbus_soc_cfg  (obj/phy_chip_v6.o.dis)
//   REG 0x600007a0
//   REG 0x60000300
//   REG 0x60000808
//   REG 0x6000080c
//   REG 0x60000814
//   REG 0x60000834
//   calls/refs chip6_phy_init_ctrl
//   calls/refs gpio_output_set
void phy_pbus_soc_cfg(void) { /* reconstruct from ASM */ }

// phy_gpio_cfg  (obj/phy_chip_v6.o.dis)
//   REG 0x60000594
//   REG 0x60000598
//   REG 0x6000059c
//   calls/refs gpio_output_set
//   calls/refs .bss.cmd_fcc_enable
//   calls/refs g_phyFuns
//   calls/refs tx_data1
//   calls/refs tx_data2
//   calls/refs tx_data3
//   calls/refs tx_data4
void phy_gpio_cfg(void) { /* reconstruct from ASM */ }

// tx_cont_en  (obj/phy_chip_v6.o.dis)
//   REG 0x60000594
//   REG 0x60000598
//   REG 0x6000059c
//   calls/refs .bss.cmd_fcc_enable
//   calls/refs g_phyFuns
//   calls/refs tx_data1
//   calls/refs tx_data2
//   calls/refs tx_data3
//   calls/refs tx_data4
void tx_cont_en(void) { /* reconstruct from ASM */ }

// tx_cont_dis  (obj/phy_chip_v6.o.dis)
//   calls/refs tx_cont_en
//   calls/refs tx_cont_dis
void tx_cont_dis(void) { /* reconstruct from ASM */ }

// tx_cont_cfg  (obj/phy_chip_v6.o.dis)
//   calls/refs tx_cont_en
//   calls/refs tx_cont_dis
void tx_cont_cfg(void) { /* reconstruct from ASM */ }

// periodic_cal  (obj/phy_chip_v6.o.dis)
//   REG 0x60000d40
//   calls/refs ets_update_cpu_frequency
//   calls/refs ets_delay_us
void periodic_cal(void) { /* reconstruct from ASM */ }

// bbpll_cal  (obj/phy_chip_v6.o.dis)
//   calls/refs ets_update_cpu_frequency
//   calls/refs ets_delay_us
//   calls/refs bbpll_cal_flag
//   calls/refs pm_set_sleep_mode
//   calls/refs bbpll_cal
//   calls/refs pm_wakeup_init
void bbpll_cal(void) { /* reconstruct from ASM */ }

// periodic_cal_top  (obj/phy_chip_v6.o.dis)
//   calls/refs pm_set_sleep_mode
//   calls/refs bbpll_cal
//   calls/refs pm_wakeup_init
//   calls/refs rx_gain_swp_step
//   calls/refs chip6_phy_init_ctrl
void periodic_cal_top(void) { /* reconstruct from ASM */ }

// register_chipv6_phy_init_param  (obj/phy_chip_v6.o.dis)
//   REG 0x60009d60
//   REG 0x60009d64
//   REG 0x60009b00
//   REG 0x60009b08
//   REG 0x60009a28
//   calls/refs chip6_phy_init_ctrl
void register_chipv6_phy_init_param(void) { /* reconstruct from ASM */ }

// ant_switch_init  (obj/phy_chip_v6.o.dis)
//   REG 0x60000710
//   REG 0x600005e8
//   REG 0x60000594
//   calls/refs .data.chip_v6_phyops
//   calls/refs g_phyFuns
//   calls/refs chip6_phy_init_ctrl
//   calls/refs register_get_phy_addr
void ant_switch_init(void) { /* reconstruct from ASM */ }

// reduce_current_init  (obj/phy_chip_v6.o.dis)
//   REG 0x60001000
//   REG 0x60001068
//   calls/refs register_get_phy_addr
void reduce_current_init(void) { /* reconstruct from ASM */ }

// rtc_mem_check  (obj/phy_chip_v6.o.dis)
//   REG 0x6000106c
void rtc_mem_check(void) { /* reconstruct from ASM */ }

// phy_afterwake_set_rfoption  (obj/phy_chip_v6.o.dis)
//   REG 0x6000106c
//   calls/refs rtc_mem_check
void phy_afterwake_set_rfoption(void) { /* reconstruct from ASM */ }

// deep_sleep_set_option  (obj/phy_chip_v6.o.dis)
//   REG 0x60001000
//   REG 0x60001080
//   calls/refs rtc_mem_check
void deep_sleep_set_option(void) { /* reconstruct from ASM */ }

// write_data_to_rtc  (obj/phy_chip_v6.o.dis)
//   REG 0x60001000
//   REG 0x60001080
void write_data_to_rtc(void) { /* reconstruct from ASM */ }

// get_data_from_rtc  (obj/phy_chip_v6.o.dis)
//   calls/refs g_phyFuns
void get_data_from_rtc(void) { /* reconstruct from ASM */ }

// set_dpd_bypass  (obj/phy_chip_v6.o.dis)
//   REG 0x60000504
//   REG 0x60000564
void set_dpd_bypass(void) { /* reconstruct from ASM */ }

// set_rf_gain_stage10  (obj/phy_chip_v6.o.dis)
//   calls/refs chip6_sleep_params
//   calls/refs g_phyFuns
void set_rf_gain_stage10(void) { /* reconstruct from ASM */ }

// get_vdd33_offset  (obj/phy_chip_v6.o.dis)
//   calls/refs chip6_sleep_params
//   calls/refs __divsi3
//   calls/refs target_power_add_backoff
void get_vdd33_offset(void) { /* reconstruct from ASM */ }

// get_phy_target_power  (obj/phy_chip_v6.o.dis)
//   calls/refs __divsi3
//   calls/refs target_power_add_backoff
//   calls/refs phy_in_vdd33_offset
//   calls/refs phy_in_most_power
//   calls/refs phy_set_most_tpw_disbg
//   calls/refs phy_set_most_tpw_index
//   calls/refs set_most_tpw
//   calls/refs chip6_phy_init_ctrl
//   calls/refs get_phy_target_power
//   calls/refs set_rf_gain_stage10
void get_phy_target_power(void) { /* reconstruct from ASM */ }

// set_most_pwr_reg  (obj/phy_chip_v6.o.dis)
//   calls/refs get_phy_target_power
//   calls/refs set_rf_gain_stage10
//   calls/refs chip6_phy_init_ctrl
//   calls/refs chip6_sleep_params
//   calls/refs .bss.cmd_fcc_enable
//   calls/refs set_most_pwr_reg
//   calls/refs __divsi3
//   calls/refs ram_set_txbb_atten
void set_most_pwr_reg(void) { /* reconstruct from ASM */ }

// tx_atten_set_interp  (obj/phy_chip_v6.o.dis)
//   calls/refs set_most_pwr_reg
//   calls/refs __divsi3
//   calls/refs ram_set_txbb_atten
//   calls/refs chip6_sleep_params
//   calls/refs g_phyFuns
//   calls/refs tx_rf_ana_gain
//   calls/refs ram_pbus_xpd_tx_on
//   calls/refs set_txdc_pbus
//   calls/refs tx_pwctrl_init_cal
//   calls/refs check_tx_pwr_cal
//   calls/refs set_rfanagain_dc_reg
//   calls/refs tx_atten_set_interp
void tx_atten_set_interp(void) { /* reconstruct from ASM */ }

// tx_pwctrl_init  (obj/phy_chip_v6.o.dis)
//   calls/refs ram_pbus_xpd_tx_on
//   calls/refs set_txdc_pbus
//   calls/refs tx_pwctrl_init_cal
//   calls/refs check_tx_pwr_cal
//   calls/refs set_rfanagain_dc_reg
//   calls/refs tx_atten_set_interp
//   calls/refs chip6_sleep_params
//   calls/refs chip6_phy_init_ctrl
//   calls/refs ram_set_txbb_atten
void tx_pwctrl_init(void) { /* reconstruct from ASM */ }

// target_power_backoff  (obj/phy_chip_v6.o.dis)
//   calls/refs tx_atten_set_interp
//   calls/refs ram_set_txbb_atten
//   calls/refs chip6_sleep_params
//   calls/refs rxmax_ext_level
//   calls/refs g_phyFuns
//   calls/refs set_txcap_reg
//   calls/refs chip_v6_rxmax_ext
//   calls/refs ets_delay_us
void target_power_backoff(void) { /* reconstruct from ASM */ }

// chip_v6_set_chan_misc  (obj/phy_chip_v6.o.dis)
//   calls/refs set_txcap_reg
//   calls/refs tx_atten_set_interp
//   calls/refs chip_v6_rxmax_ext
//   calls/refs ets_delay_us
//   calls/refs phy_in_most_power
//   calls/refs chip6_sleep_params
//   calls/refs phy_set_most_tpw_flag
void chip_v6_set_chan_misc(void) { /* reconstruct from ASM */ }

// phy_set_most_tpw  (obj/phy_chip_v6.o.dis)
//   calls/refs tx_atten_set_interp
//   calls/refs chip6_phy_init_ctrl
//   calls/refs phy_set_most_tpw_flag
//   calls/refs set_most_tpw
void phy_set_most_tpw(void) { /* reconstruct from ASM */ }

// phy_get_most_tpw  (obj/phy_chip_v6.o.dis)
//   calls/refs phy_in_vdd33_offset
//   calls/refs get_vdd33_offset
void phy_get_most_tpw(void) { /* reconstruct from ASM */ }

// phy_vdd33_set_tpw  (obj/phy_chip_v6.o.dis)
//   REG 0x60009830
//   calls/refs get_vdd33_offset
void phy_vdd33_set_tpw(void) { /* reconstruct from ASM */ }

// get_adc_rand  (obj/phy_chip_v6.o.dis)
//   calls/refs adc_rand_noise
void get_adc_rand(void) { /* reconstruct from ASM */ }

// phy_get_rand  (obj/phy_chip_v6.o.dis)
//   calls/refs chip6_sleep_params
//   calls/refs do_pwctrl_flag
//   calls/refs tx_pwctrl_init
void phy_get_rand(void) { /* reconstruct from ASM */ }

// phy_tx_pwctrl_cali  (obj/phy_chip_v6.o.dis)
//   calls/refs tx_pwctrl_init
void phy_tx_pwctrl_cali(void) { /* reconstruct from ASM */ }

// phy_check_data_table  (obj/phy_chip_v6.o.dis)
//   REG 0x600005e8
//   REG 0x60009a34
//   calls/refs ets_delay_us
void phy_check_data_table(void) { /* reconstruct from ASM */ }

// phy_after_init_enrx  (obj/phy_chip_v6.o.dis)
//   REG 0x60009820
//   calls/refs ets_delay_us
void phy_after_init_enrx(void) { /* reconstruct from ASM */ }

// phy_set_rx11b_reg  (obj/phy_chip_v6.o.dis)
//   REG 0x6000073c
void phy_set_rx11b_reg(void) { /* reconstruct from ASM */ }

// phy_set_powerup_option  (obj/phy_chip_v6.o.dis)
//   calls/refs chip6_sleep_params
//   calls/refs phy_txpwr_diff_flash
//   calls/refs phy_tx_pwr_error
void phy_set_powerup_option(void) { /* reconstruct from ASM */ }

// phy_get_txpwr_param  (obj/phy_chip_v6.o.dis)
//   calls/refs chip6_sleep_params
void phy_get_txpwr_param(void) { /* reconstruct from ASM */ }

// phy_get_rxnf_param  (obj/phy_chip_v6.o.dis)
//   calls/refs phy_freq_offset
//   calls/refs phy_meas_freq_offset
void phy_get_rxnf_param(void) { /* reconstruct from ASM */ }

// phy_get_freq_param  (obj/phy_chip_v6.o.dis)
//   REG 0x60009c04
void phy_get_freq_param(void) { /* reconstruct from ASM */ }

// dig_11b_filt_sel  (obj/phy_chip_v6.o.dis)
//   calls/refs g_phyFuns
//   calls/refs chan14_mic_most_power
//   calls/refs chip6_sleep_params
//   calls/refs phy_in_most_power_bk
//   calls/refs dig_11b_filt_sel
//   calls/refs phy_set_most_tpw
void dig_11b_filt_sel(void) { /* reconstruct from ASM */ }

// chan14_mic_cfg  (obj/phy_chip_v6.o.dis)
//   calls/refs dig_11b_filt_sel
//   calls/refs phy_set_most_tpw
//   calls/refs chan14_mic_en
//   calls/refs chan14_mic_flag
//   calls/refs phy_in_most_power_bk
//   calls/refs phy_in_most_power
//   calls/refs chan14_mic_most_power
//   calls/refs chan14_mic_cfg
void chan14_mic_cfg(void) { /* reconstruct from ASM */ }

// chan14_mic_enable  (obj/phy_chip_v6.o.dis)
//   calls/refs chan14_mic_cfg
//   calls/refs .rodata.str1.1
//   calls/refs ets_printf
void chan14_mic_enable(void) { /* reconstruct from ASM */ }

// phy_version_print  (obj/phy_chip_v6.o.dis)
//   calls/refs ets_printf
//   calls/refs chip6_sleep_params
//   calls/refs .rodata.str1.1
//   calls/refs noise_array
//   calls/refs phy_rx_gain_dc_table
//   calls/refs tsen_meas
void phy_version_print(void) { /* reconstruct from ASM */ }

// phy_init_print  (obj/phy_chip_v6.o.dis)
//   REG 0x60009a34
//   calls/refs tsen_meas
//   calls/refs ets_printf
void phy_init_print(void) { /* reconstruct from ASM */ }

// force_rx_gain  (obj/phy_chip_v6.o.dis)
//   REG 0x60009860
//   REG 0x60009b48
//   calls/refs rx_table_renew_en
//   calls/refs .rodata
//   calls/refs phy_rx_gain_dc_table
//   calls/refs .data.phy_rx_gain_max
//   calls/refs chip6_sleep_params
//   calls/refs chip6_phy_init_ctrl
//   calls/refs g_phyFuns
//   calls/refs memcpy
//   calls/refs gen_rx_gain_table
//   calls/refs set_rx_gain_testchip_50
void force_rx_gain(void) { /* reconstruct from ASM */ }

// set_rx_gain_table  (obj/phy_chip_v6.o.dis)
//   REG 0x60009b60
//   REG 0x60009b0c
//   REG 0x60009d40
//   REG 0x60009b6c
//   REG 0x60009b68
//   REG 0x60009b50
//   REG 0x60009d18
//   REG 0x600098ec
//   REG 0x60009988
//   REG 0x60009b48
//   REG 0x60009b28
//   REG 0x60009a34
//   REG 0x60009b44
//   REG 0x60009d70
//   REG 0x600098a0
//   REG 0x60009b64
//   REG 0x60009b5c
//   REG 0x60009d10
//   REG 0x60009d24
//   REG 0x60009b58
//   REG 0x60009d4c
//   REG 0x60009d20
//   REG 0x60009d44
//   REG 0x60009838
//   REG 0x60009c48
//   REG 0x60009c4c
//   REG 0x60009d1c
//   REG 0x60009a28
//   REG 0x600005c0
//   calls/refs memcpy
//   calls/refs gen_rx_gain_table
//   calls/refs set_rx_gain_testchip_50
//   calls/refs .data.phy_rx_gain_max
//   calls/refs chip6_phy_init_ctrl
//   calls/refs rxmax_ext_level
//   calls/refs g_phyFuns
//   calls/refs rx_table_renew_en
//   calls/refs chip_v6_rxmax_ext_dig
//   calls/refs set_rx_gain_table
//   calls/refs dig_11b_filt_sel
void set_rx_gain_table(void) { /* reconstruct from ASM */ }

// phy_bb_rx_cfg  (obj/phy_chip_v6.o.dis)
//   calls/refs chip_v6_rxmax_ext_dig
//   calls/refs set_rx_gain_table
//   calls/refs dig_11b_filt_sel
//   calls/refs g_phyFuns
//   calls/refs chip6_sleep_params
//   calls/refs chip6_phy_init_ctrl
//   calls/refs tx_rf_ana_gain
//   calls/refs rx_table_renew_en
//   calls/refs phy_pbus_soc_cfg
//   calls/refs rc_cal
//   calls/refs init_cal_dcoffset
//   calls/refs txpwr_offset
void phy_bb_rx_cfg(void) { /* reconstruct from ASM */ }

// chip_v6_initialize_bb  (obj/phy_chip_v6.o.dis)
//   REG 0x60009b64
//   REG 0x60009d68
//   calls/refs phy_pbus_soc_cfg
//   calls/refs rc_cal
//   calls/refs init_cal_dcoffset
//   calls/refs txpwr_offset
//   calls/refs tx_cap_init
//   calls/refs tx_pwctrl_init
//   calls/refs ram_rfcal_txiq
//   calls/refs chip_v6_set_chan
//   calls/refs phy_bb_rx_cfg
//   calls/refs noise_init
//   calls/refs tx_pwctrl_bg_init
//   calls/refs chip_v6_set_chan_wakeup_exit
void chip_v6_initialize_bb(void) { /* reconstruct from ASM */ }

// set_cca  (obj/phy_chip_v6.o.dis)
//   calls/refs phy_freq_offset
//   calls/refs phy_tx_pwr_error
//   calls/refs chip6_sleep_params
//   calls/refs .rodata.str1.1
//   calls/refs phy_meas_freq_offset
//   calls/refs read_hw_noisefloor
//   calls/refs ets_printf
void set_cca(void) { /* reconstruct from ASM */ }

// phy_para_print  (obj/phy_chip_v6.o.dis)
//   REG 0x60000594
//   REG 0x600005e8
//   calls/refs read_hw_noisefloor
//   calls/refs ets_printf
//   calls/refs ets_delay_us
void phy_para_print(void) { /* reconstruct from ASM */ }

// sleep_set_rxpbus  (obj/phy_chip_v6.o.dis)
//   REG 0x6000073c
//   REG 0x60000714
//   REG 0x60001100
//   REG 0x60001060
//   REG 0x60001064
//   REG 0x6000106c
//   REG 0x6000107c
//   REG 0x60009b64
//   REG 0x60009d68
//   calls/refs ets_delay_us
//   calls/refs sleep_mode_flag
//   calls/refs .bss.re_entry$4193
//   calls/refs phy_in_most_power
//   calls/refs chip6_phy_init_ctrl
//   calls/refs chip6_sleep_params
//   calls/refs phy_freq_offset
//   calls/refs init_rf_no_cal
//   calls/refs phy_rx_gain_dc_table
//   calls/refs rx_table_renew_en
//   calls/refs .data.chip_v6_phyops
//   calls/refs test_print_time
void sleep_set_rxpbus(void) { /* reconstruct from ASM */ }

// register_chipv6_phy  (obj/phy_chip_v6.o.dis)
//   REG 0x60000710
//   REG 0x60009830
//   REG 0x60000d00
//   calls/refs fix_cache_bug
//   calls/refs register_chipv6_phy_init_param
//   calls/refs set_crystal_uart
//   calls/refs ant_switch_init
//   calls/refs phy_gpio_cfg
//   calls/refs tx_cont_dis
//   calls/refs write_data_to_rtc
//   calls/refs phy_check_data_table
//   calls/refs reduce_current_init
//   calls/refs register_phy_ops
//   calls/refs chip_v6_set_chan
//   calls/refs rtc_mem_backup
void register_chipv6_phy(void) { /* reconstruct from ASM */ }

// phy_wakeup_rf  (obj/phy_chip_v6.o.dis)
//   REG 0x60000710
//   calls/refs ets_printf
//   calls/refs vPortETSIntrLock
//   calls/refs rf_i2c_init
//   calls/refs set_txcap_reg
//   calls/refs tx_cont_en
//   calls/refs tx_cont_dis
//   calls/refs sleep_set_rxpbus
//   calls/refs vPortETSIntrUnlock
//   calls/refs g_phyFuns
//   calls/refs sleep_mode_flag
//   calls/refs pm_set_sleep_mode
void phy_wakeup_rf(void) { /* reconstruct from ASM */ }

// phy_close_rf  (obj/phy_chip_v6.o.dis)
//   REG 0x60000710
//   REG 0x60009b4c
//   calls/refs pm_set_sleep_mode
//   calls/refs sleep_set_rxpbus
//   calls/refs g_phyFuns
//   calls/refs .rodata.str1.1
//   calls/refs reg_read
//   calls/refs ets_printf
//   calls/refs uart_wait_idle
//   calls/refs pm_open_rf
//   calls/refs phy_wakeup_rf
//   calls/refs phy_close_rf
//   calls/refs pm_set_sleep_cycles
//   calls/refs rtc_light_sleep_start
void phy_close_rf(void) { /* reconstruct from ASM */ }

// phy_rx_debug  (obj/phy_chip_v6.o.dis)
//   calls/refs reg_read
//   calls/refs ets_printf
//   calls/refs uart_wait_idle
//   calls/refs pm_open_rf
//   calls/refs phy_wakeup_rf
//   calls/refs phy_close_rf
//   calls/refs pm_set_sleep_mode
//   calls/refs pm_set_sleep_cycles
//   calls/refs rtc_light_sleep_start
//   calls/refs rtc_wakeup_init
//   calls/refs pm_wakeup_init
void phy_rx_debug(void) { /* reconstruct from ASM */ }

// ram_pbus_set_rxgain  (obj/phy_chip_v6_ana.o.dis)
//   REG 0x60000594
//   REG 0x60009b08
//   REG 0x600005a0
//   calls/refs g_phyFuns
//   calls/refs ets_delay_us
void ram_pbus_set_rxgain(void) { /* reconstruct from ASM */ }

// ram_pbus_debugmode  (obj/phy_chip_v6_ana.o.dis)
//   calls/refs ets_delay_us
//   calls/refs g_phyFuns
void ram_pbus_debugmode(void) { /* reconstruct from ASM */ }

// ram_pbus_xpd_tx_on  (obj/phy_chip_v6_ana.o.dis)
//   calls/refs g_phyFuns
//   calls/refs vga_lna_dcap
//   calls/refs __divsi3
void ram_pbus_xpd_tx_on(void) { /* reconstruct from ASM */ }

// chip_v6_rxmax_ext_ana  (obj/phy_chip_v6_ana.o.dis)
//   calls/refs __divsi3
//   calls/refs g_phyFuns
//   calls/refs rxmax_ext_level
//   calls/refs chip_v6_rxmax_ext_ana
void chip_v6_rxmax_ext_ana(void) { /* reconstruct from ASM */ }

// ram_chip_v6_rx_init  (obj/phy_chip_v6_ana.o.dis)
//   REG 0x60000d50
//   REG 0x60000d5c
//   calls/refs chip_v6_rxmax_ext_ana
//   calls/refs g_phyFuns
//   calls/refs ets_delay_us
void ram_chip_v6_rx_init(void) { /* reconstruct from ASM */ }

// tsen_meas  (obj/phy_chip_v6_ana.o.dis)
//   REG 0x60000594
//   REG 0x60000d5c
//   REG 0x60000d50
//   calls/refs ets_delay_us
//   calls/refs g_phyFuns
//   calls/refs read_sar_dout
void tsen_meas(void) { /* reconstruct from ASM */ }

// readvdd33  (obj/phy_chip_v6_ana.o.dis)
//   calls/refs ets_delay_us
//   calls/refs read_sar_dout
//   calls/refs chip6_phy_init_ctrl
//   calls/refs chip6_sleep_params
//   calls/refs g_phyFuns
//   calls/refs readvdd33
void readvdd33(void) { /* reconstruct from ASM */ }

// txpwr_offset  (obj/phy_chip_v6_ana.o.dis)
//   calls/refs readvdd33
//   calls/refs g_phyFuns
void txpwr_offset(void) { /* reconstruct from ASM */ }

// ram_ana_inf_gating_en  (obj/phy_chip_v6_ana.o.dis)
//   calls/refs g_phyFuns
void ram_ana_inf_gating_en(void) { /* reconstruct from ASM */ }

// ram_restart_cal  (obj/phy_chip_v6_ana.o.dis)
//   calls/refs g_phyFuns
//   calls/refs .rodata.str1.1
//   calls/refs ets_delay_us
//   calls/refs ets_printf
void ram_restart_cal(void) { /* reconstruct from ASM */ }

// wait_rfpll_cal_end  (obj/phy_chip_v6_ana.o.dis)
//   calls/refs ets_delay_us
//   calls/refs ets_printf
//   calls/refs __floatunsidf
//   calls/refs __divdf3
//   calls/refs __truncdfsf2
//   calls/refs __mulsf3
//   calls/refs __divsf3
//   calls/refs __subsf3
//   calls/refs __fixunssfsi
//   calls/refs __floatsisf
void wait_rfpll_cal_end(void) { /* reconstruct from ASM */ }

// ram_rfpll_set_freq  (obj/phy_chip_v6_ana.o.dis)
//   REG 0x600005c8
//   calls/refs __floatunsidf
//   calls/refs __divdf3
//   calls/refs __truncdfsf2
//   calls/refs __mulsf3
//   calls/refs __divsf3
//   calls/refs __subsf3
//   calls/refs __fixunssfsi
//   calls/refs __floatsisf
//   calls/refs g_phyFuns
//   calls/refs ram_rfpll_set_freq
//   calls/refs wait_rfpll_cal_end
void ram_rfpll_set_freq(void) { /* reconstruct from ASM */ }

// set_rf_freq_offset  (obj/phy_chip_v6_ana.o.dis)
//   REG 0x600005c8
//   calls/refs ram_rfpll_set_freq
//   calls/refs wait_rfpll_cal_end
//   calls/refs g_phyFuns
//   calls/refs .rodata.CSWTCH$77
//   calls/refs .rodata
//   calls/refs chip6_phy_init_ctrl
//   calls/refs rfpll_sdm_reg
void set_rf_freq_offset(void) { /* reconstruct from ASM */ }

// ram_set_channel_freq  (obj/phy_chip_v6_ana.o.dis)
//   REG 0x60009830
//   REG 0x60000d00
//   REG 0x60009b14
//   calls/refs ram_rfpll_set_freq
//   calls/refs wait_rfpll_cal_end
//   calls/refs chip6_phy_init_ctrl
//   calls/refs chip6_sleep_params
//   calls/refs rfpll_unlock
//   calls/refs or_pll_cap_last
//   calls/refs g_phyFuns
//   calls/refs pll_cap_m
//   calls/refs .rodata.CSWTCH$79
//   calls/refs __divsi3
//   calls/refs ram_set_channel_freq
//   calls/refs ets_delay_us
void ram_set_channel_freq(void) { /* reconstruct from ASM */ }

// chip_60_set_channel  (obj/phy_chip_v6_ana.o.dis)
//   REG 0x60000d60
//   calls/refs __divsi3
//   calls/refs ram_set_channel_freq
//   calls/refs ets_delay_us
//   calls/refs phy_dig_spur_set
//   calls/refs phy_dig_spur_prot
//   calls/refs sleep_mode_flag
//   calls/refs .rodata.str1.1
//   calls/refs chip6_sleep_params
//   calls/refs phy_freq_offset
//   calls/refs chip6_phy_init_ctrl
//   calls/refs chan14_mic_en
//   calls/refs ets_printf
void chip_60_set_channel(void) { /* reconstruct from ASM */ }

// chip_v6_set_chan  (obj/phy_chip_v6_ana.o.dis)
//   calls/refs ets_printf
//   calls/refs pm_set_sleep_mode
//   calls/refs stop_dig_rx
//   calls/refs chip_60_set_channel
//   calls/refs chip_v6_set_chan_misc
//   calls/refs bbpll_cal
//   calls/refs pm_wakeup_init
//   calls/refs phy_after_init_enrx
//   calls/refs start_dig_rx
//   calls/refs chan14_mic_cfg
//   calls/refs chip6_phy_init_ctrl
//   calls/refs phy_freq_offset
void chip_v6_set_chan(void) { /* reconstruct from ASM */ }

// chip_v6_set_chan_offset  (obj/phy_chip_v6_ana.o.dis)
//   REG 0x600005c8
//   calls/refs chip_v6_set_chan
//   calls/refs chip6_sleep_params
//   calls/refs phy_freq_offset
//   calls/refs chip6_phy_init_ctrl
//   calls/refs chip_60_set_channel
void chip_v6_set_chan_offset(void) { /* reconstruct from ASM */ }

// chip_v6_set_chan_wakeup  (obj/phy_chip_v6_ana.o.dis)
//   REG 0x60000504
//   REG 0x60000564
//   calls/refs chip_60_set_channel
//   calls/refs chip6_sleep_params
void chip_v6_set_chan_wakeup(void) { /* reconstruct from ASM */ }

// low_power_set  (obj/phy_chip_v6_ana.o.dis)
//   REG 0x60000710
//   REG 0x60000d5c
//   REG 0x60000d50
//   REG 0x60000d60
//   calls/refs tout_dis_txpwr_track
//   calls/refs g_phyFuns
//   calls/refs sleep_mode_flag
//   calls/refs chip6_phy_init_ctrl
//   calls/refs pm_set_sleep_mode
//   calls/refs ets_delay_us
//   calls/refs read_sar_dout
//   calls/refs pm_wakeup_init
void low_power_set(void) { /* reconstruct from ASM */ }

// test_tout  (obj/phy_chip_v6_ana.o.dis)
//   calls/refs pm_set_sleep_mode
//   calls/refs ets_delay_us
//   calls/refs read_sar_dout
//   calls/refs pm_wakeup_init
void test_tout(void) { /* reconstruct from ASM */ }

// check_data_flag  (obj/phy_chip_v6_ana.o.dis)
//   calls/refs chip6_sleep_params
void check_data_flag(void) { /* reconstruct from ASM */ }

// phy_get_check_flag  (obj/phy_chip_v6_ana.o.dis)
//   REG 0x60000710
//   REG 0x60000d50
//   REG 0x60000d5c
//   REG 0x60000d60
//   calls/refs sleep_mode_flag
//   calls/refs g_phyFuns
//   calls/refs chip6_phy_init_ctrl
//   calls/refs pm_set_sleep_mode
//   calls/refs readvdd33
//   calls/refs pm_wakeup_init
void phy_get_check_flag(void) { /* reconstruct from ASM */ }

// phy_get_vdd33  (obj/phy_chip_v6_ana.o.dis)
//   REG 0x60000710
//   REG 0x60000d50
//   REG 0x60000d54
//   REG 0x60000d58
//   REG 0x60000d5c
//   REG 0x60000d80
//   REG 0x60000d60
//   calls/refs pm_set_sleep_mode
//   calls/refs readvdd33
//   calls/refs pm_wakeup_init
//   calls/refs g_phyFuns
//   calls/refs tout_dis_txpwr_track
//   calls/refs chip6_phy_init_ctrl
//   calls/refs ets_delay_us
void phy_get_vdd33(void) { /* reconstruct from ASM */ }

// phy_adc_read_fast  (obj/phy_chip_v6_ana.o.dis)
//   REG 0x60000d40
//   calls/refs ets_delay_us
//   calls/refs g_phyFuns
void phy_adc_read_fast(void) { /* reconstruct from ASM */ }

// rf_i2c_init  (obj/phy_chip_v6_ana.o.dis)
//   REG 0x60000700
//   REG 0x60000710
//   REG 0x600005e8
//   REG 0x600005a0
//   REG 0x60000598
//   calls/refs chip6_sleep_params
//   calls/refs init_rf_no_cal
//   calls/refs g_phyFuns
//   calls/refs ets_delay_us
//   calls/refs chip_v6_set_chan
//   calls/refs chip_v6_set_chan_wakeup
//   calls/refs rf_i2c_init
void rf_i2c_init(void) { /* reconstruct from ASM */ }

// chip_v6_rf_init  (obj/phy_chip_v6_ana.o.dis)
//   calls/refs ets_delay_us
//   calls/refs chip_v6_set_chan
//   calls/refs chip_v6_set_chan_wakeup
//   calls/refs rf_i2c_init
//   calls/refs g_phyFuns
void chip_v6_rf_init(void) { /* reconstruct from ASM */ }

// ram_rfpll_reset  (obj/phy_chip_v6_ana.o.dis)
//   calls/refs g_phyFuns
void ram_rfpll_reset(void) { /* reconstruct from ASM */ }

// set_txcap_reg  (obj/phy_chip_v6_ana.o.dis)
//   REG 0x600005c8
//   calls/refs chip6_sleep_params
//   calls/refs rxmax_ext_level
//   calls/refs g_phyFuns
//   calls/refs set_txcap_reg
//   calls/refs tx_atten_set_interp
//   calls/refs wait_rfpll_cal_end
//   calls/refs chip_v6_rxmax_ext
void set_txcap_reg(void) { /* reconstruct from ASM */ }

// chip_v6_set_chan_wakeup_exit  (obj/phy_chip_v6_ana.o.dis)
//   calls/refs set_txcap_reg
//   calls/refs tx_atten_set_interp
//   calls/refs wait_rfpll_cal_end
//   calls/refs chip_v6_rxmax_ext
void chip_v6_set_chan_wakeup_exit(void) { /* reconstruct from ASM */ }

// txbbgain2dcoindex  (obj/phy_chip_v6_cal.o.dis)
//   calls/refs .rodata.CSWTCH$156
void txbbgain2dcoindex(void) { /* reconstruct from ASM */ }

// dcoindex2txbbgain  (obj/phy_chip_v6_cal.o.dis)
void dcoindex2txbbgain(void) { /* reconstruct from ASM */ }

// set_rfanagain_dc_reg  (obj/phy_chip_v6_cal.o.dis)
//   calls/refs chip6_sleep_params
//   calls/refs g_phyFuns
//   calls/refs txbbgain2dcoindex
void set_rfanagain_dc_reg(void) { /* reconstruct from ASM */ }

// set_txdc_pbus  (obj/phy_chip_v6_cal.o.dis)
//   calls/refs txbbgain2dcoindex
//   calls/refs .rodata.CSWTCH$156
//   calls/refs g_phyFuns
//   calls/refs tx_rf_ana_gain
//   calls/refs set_txdc_pbus
//   calls/refs set_rfanagain_dc_reg
void set_txdc_pbus(void) { /* reconstruct from ASM */ }

// init_cal_dcoffset  (obj/phy_chip_v6_cal.o.dis)
//   calls/refs set_txdc_pbus
//   calls/refs set_rfanagain_dc_reg
//   calls/refs .rodata.CSWTCH$161
void init_cal_dcoffset(void) { /* reconstruct from ASM */ }

// get_rf_gain_qdb  (obj/phy_chip_v6_cal.o.dis)
//   calls/refs get_rf_gain_qdb
void get_rf_gain_qdb(void) { /* reconstruct from ASM */ }

// correct_rf_ana_gain  (obj/phy_chip_v6_cal.o.dis)
//   calls/refs get_rf_gain_qdb
//   calls/refs g_phyFuns
void correct_rf_ana_gain(void) { /* reconstruct from ASM */ }

// meas_tone_pwr_db  (obj/phy_chip_v6_cal.o.dis)
//   calls/refs chip6_sleep_params
//   calls/refs chip6_phy_init_ctrl
void meas_tone_pwr_db(void) { /* reconstruct from ASM */ }

// get_fcc_1m2m_pwr_offset  (obj/phy_chip_v6_cal.o.dis)
//   REG 0x600005b8
//   calls/refs g_phyFuns
void get_fcc_1m2m_pwr_offset(void) { /* reconstruct from ASM */ }

// txiq_get_mis_pwr  (obj/phy_chip_v6_cal.o.dis)
//   calls/refs g_phyFuns
//   calls/refs check_result
//   calls/refs .rodata.str1.1
//   calls/refs txiq_get_mis_pwr
//   calls/refs __divsi3
//   calls/refs ets_printf
void txiq_get_mis_pwr(void) { /* reconstruct from ASM */ }

// txiq_cover  (obj/phy_chip_v6_cal.o.dis)
//   REG 0x60009860
//   REG 0x60009a28
//   REG 0x6000983c
//   REG 0x60009864
//   calls/refs txiq_get_mis_pwr
//   calls/refs __divsi3
//   calls/refs ets_printf
//   calls/refs g_phyFuns
//   calls/refs .rodata.str1.1
//   calls/refs ram_pbus_xpd_tx_on
//   calls/refs set_txdc_pbus
//   calls/refs txiq_cover
void txiq_cover(void) { /* reconstruct from ASM */ }

// ram_rfcal_txiq  (obj/phy_chip_v6_cal.o.dis)
//   calls/refs ram_pbus_xpd_tx_on
//   calls/refs set_txdc_pbus
//   calls/refs txiq_cover
//   calls/refs ets_printf
//   calls/refs chip6_sleep_params
//   calls/refs g_phyFuns
//   calls/refs chip6_phy_init_ctrl
//   calls/refs check_result
//   calls/refs ets_delay_us
//   calls/refs __divsi3
//   calls/refs __udivsi3
void ram_rfcal_txiq(void) { /* reconstruct from ASM */ }

// rc_cal  (obj/phy_chip_v6_cal.o.dis)
//   calls/refs ets_delay_us
//   calls/refs __divsi3
//   calls/refs __udivsi3
//   calls/refs chip6_sleep_params
//   calls/refs .rodata
//   calls/refs chip6_phy_init_ctrl
//   calls/refs phy_set_most_tpw_index
//   calls/refs get_fcc_1m2m_pwr_offset
void rc_cal(void) { /* reconstruct from ASM */ }

// get_target_power_offset  (obj/phy_chip_v6_cal.o.dis)
//   calls/refs get_fcc_1m2m_pwr_offset
//   calls/refs get_target_power_offset
void get_target_power_offset(void) { /* reconstruct from ASM */ }

// ram_set_txbb_atten  (obj/phy_chip_v6_cal.o.dis)
//   calls/refs get_target_power_offset
void ram_set_txbb_atten(void) { /* reconstruct from ASM */ }

// get_pwctrl_correct  (obj/phy_chip_v6_cal.o.dis)
//   REG 0x60000d5c
//   REG 0x60000d50
//   REG 0x60000d60
void get_pwctrl_correct(void) { /* reconstruct from ASM */ }

// tx_pwctrl_bg_init  (obj/phy_chip_v6_cal.o.dis)
//   REG 0x60000d80
void tx_pwctrl_bg_init(void) { /* reconstruct from ASM */ }

// read_sar_dout  (obj/phy_chip_v6_cal.o.dis)
//   calls/refs g_phyFuns
//   calls/refs read_sar_dout
void read_sar_dout(void) { /* reconstruct from ASM */ }

// get_sar_dout  (obj/phy_chip_v6_cal.o.dis)
//   REG 0x60000d60
//   REG 0x60000560
//   calls/refs read_sar_dout
//   calls/refs phy_tx_power_out
//   calls/refs phy_tx_pwr_error
//   calls/refs tx_pwctrl_track_num
//   calls/refs chip6_sleep_params
//   calls/refs .rodata.str1.1
//   calls/refs tx_rf_ana_gain
//   calls/refs get_sar_dout
//   calls/refs get_target_power_offset
//   calls/refs get_pwctrl_correct
//   calls/refs ets_printf
//   calls/refs correct_rf_ana_gain
void get_sar_dout(void) { /* reconstruct from ASM */ }

// tx_pwctrl_cal  (obj/phy_chip_v6_cal.o.dis)
//   REG 0x60000d50
//   calls/refs get_sar_dout
//   calls/refs get_target_power_offset
//   calls/refs get_pwctrl_correct
//   calls/refs ets_printf
//   calls/refs correct_rf_ana_gain
//   calls/refs set_txdc_pbus
//   calls/refs set_rfanagain_dc_reg
//   calls/refs tx_atten_set_interp
//   calls/refs rtc_mem_backup
//   calls/refs chip6_phy_init_ctrl
//   calls/refs phy_set_most_tpw_disbg
//   calls/refs tout_dis_txpwr_track
void tx_pwctrl_cal(void) { /* reconstruct from ASM */ }

// tx_pwctrl_background  (obj/phy_chip_v6_cal.o.dis)
//   REG 0x60000d50
//   calls/refs get_phy_target_power
//   calls/refs tx_pwctrl_cal
//   calls/refs tx_pwctrl_bg_init
//   calls/refs periodic_cal_top
//   calls/refs ets_delay_us
//   calls/refs read_sar_dout
void tx_pwctrl_background(void) { /* reconstruct from ASM */ }

// ram_get_fm_sar_dout  (obj/phy_chip_v6_cal.o.dis)
//   REG 0x60000d4c
//   REG 0x60009864
//   calls/refs ets_delay_us
//   calls/refs read_sar_dout
//   calls/refs g_phyFuns
void ram_get_fm_sar_dout(void) { /* reconstruct from ASM */ }

// ram_cal_tos_v60  (obj/phy_chip_v6_cal.o.dis)
//   calls/refs ets_delay_us
void ram_cal_tos_v60(void) { /* reconstruct from ASM */ }

// ram_get_bb_atten  (obj/phy_chip_v6_cal.o.dis)
//   calls/refs g_phyFuns
//   calls/refs .rodata.str1.1
//   calls/refs ets_printf
void ram_get_bb_atten(void) { /* reconstruct from ASM */ }

// ram_rfcal_txcap  (obj/phy_chip_v6_cal.o.dis)
//   calls/refs ets_printf
//   calls/refs chip6_phy_init_ctrl
//   calls/refs g_phyFuns
//   calls/refs .rodata.str1.1
//   calls/refs chip6_sleep_params
//   calls/refs ets_delay_us
void ram_rfcal_txcap(void) { /* reconstruct from ASM */ }

// ram_rfcal_pwrctrl  (obj/phy_chip_v6_cal.o.dis)
//   calls/refs ets_delay_us
//   calls/refs ets_printf
//   calls/refs tx_rf_ana_gain
//   calls/refs chip6_sleep_params
//   calls/refs rfcal_bb_atten_init
//   calls/refs g_phyFuns
//   calls/refs set_txdc_pbus
//   calls/refs ram_rfcal_pwrctrl
//   calls/refs set_rfanagain_dc_reg
//   calls/refs correct_rf_ana_gain
void ram_rfcal_pwrctrl(void) { /* reconstruct from ASM */ }

// cal_rf_ana_gain  (obj/phy_chip_v6_cal.o.dis)
//   calls/refs set_txdc_pbus
//   calls/refs ram_rfcal_pwrctrl
//   calls/refs set_rfanagain_dc_reg
//   calls/refs correct_rf_ana_gain
//   calls/refs rfcal_bb_atten_init
//   calls/refs meas_tone_pwr_db
void cal_rf_ana_gain(void) { /* reconstruct from ASM */ }

// tx_pwr_backoff  (obj/phy_chip_v6_cal.o.dis)
//   REG 0x60000580
//   REG 0x6000058c
//   REG 0x60000588
//   REG 0x60000584
//   REG 0x600005e4
//   calls/refs ram_rfcal_pwrctrl
//   calls/refs meas_tone_pwr_db
//   calls/refs .rodata.str1.1
//   calls/refs __muldi3
//   calls/refs __divdi3
//   calls/refs ets_printf
void tx_pwr_backoff(void) { /* reconstruct from ASM */ }

// ram_rxiq_get_mis  (obj/phy_chip_v6_cal.o.dis)
//   calls/refs __muldi3
//   calls/refs __divdi3
//   calls/refs ets_printf
//   calls/refs g_phyFuns
//   calls/refs check_result
//   calls/refs rxiq_cover_fail_num
void ram_rxiq_get_mis(void) { /* reconstruct from ASM */ }

// ram_rxiq_cover_mg_mp  (obj/phy_chip_v6_cal.o.dis)
//   calls/refs g_phyFuns
void ram_rxiq_cover_mg_mp(void) { /* reconstruct from ASM */ }

// ram_rfcal_rxiq  (obj/phy_chip_v6_cal.o.dis)
//   REG 0x60000560
//   calls/refs g_phyFuns
//   calls/refs chip6_sleep_params
void ram_rfcal_rxiq(void) { /* reconstruct from ASM */ }

// dpd_scale_set  (obj/phy_chip_v6_cal.o.dis)
//   calls/refs g_phyFuns
void dpd_scale_set(void) { /* reconstruct from ASM */ }

// dpd_mem_write  (obj/phy_chip_v6_cal.o.dis)
//   calls/refs rfcal_bb_atten_init
//   calls/refs ram_rfcal_pwrctrl
//   calls/refs meas_tone_pwr_db
void dpd_mem_write(void) { /* reconstruct from ASM */ }

// tx_pwr_backoff_old  (obj/phy_chip_v6_cal.o.dis)
//   calls/refs ram_rfcal_pwrctrl
//   calls/refs meas_tone_pwr_db
void tx_pwr_backoff_old(void) { /* reconstruct from ASM */ }

// unsign_to_sign  (obj/phy_chip_v6_cal.o.dis)
//   REG 0x60009800
//   REG 0x600098dc
//   calls/refs phy_meas_freq_offset
void unsign_to_sign(void) { /* reconstruct from ASM */ }

// phy_get_bb_freqoffset  (obj/phy_chip_v6_cal.o.dis)
//   REG 0x60000d48
//   REG 0x60009d74
//   REG 0x60009800
void phy_get_bb_freqoffset(void) { /* reconstruct from ASM */ }

// phy_get_bb_evm  (obj/phy_chip_v6_cal.o.dis)
//   calls/refs vPortEnterCritical
//   calls/refs Cache_Read_Disable
//   calls/refs phy_get_bb_evm
//   calls/refs Cache_Read_Enable_New
//   calls/refs vPortExitCritical
void phy_get_bb_evm(void) { /* reconstruct from ASM */ }

// fix_cache_bug  (obj/phy_chip_v6_cal.o.dis)
//   calls/refs vPortEnterCritical
//   calls/refs Cache_Read_Disable
//   calls/refs phy_get_bb_evm
//   calls/refs Cache_Read_Enable_New
//   calls/refs vPortExitCritical
void fix_cache_bug(void) { /* reconstruct from ASM */ }

// chip_v6_unset_chanfreq  (obj/phy_chip_v6_unused.o.dis)
void chip_v6_unset_chanfreq(void) { /* reconstruct from ASM */ }

// chip_v6_get_sense  (obj/phy_chip_v6_unused.o.dis)
void chip_v6_get_sense(void) { /* reconstruct from ASM */ }

// chip_v6_set_sense  (obj/phy_chip_v6_unused.o.dis)
void chip_v6_set_sense(void) { /* reconstruct from ASM */ }

// pm_usec2rtc  (obj/phy_sleep.o.dis)
//   calls/refs __udivsi3
//   calls/refs __udivdi3
void pm_usec2rtc(void) { /* reconstruct from ASM */ }

// pm_usec2rtc_64  (obj/phy_sleep.o.dis)
//   calls/refs __udivdi3
void pm_usec2rtc_64(void) { /* reconstruct from ASM */ }

// pm_rtc2usec  (obj/phy_sleep.o.dis)
//   REG 0x6000071c
//   REG 0x60000704
//   calls/refs periodic_cal_sat
void pm_rtc2usec(void) { /* reconstruct from ASM */ }

// pm_set_sleep_cycles  (obj/phy_sleep.o.dis)
//   REG 0x60000764
//   REG 0x60000740
//   REG 0x60000744
//   REG 0x60000700
//   REG 0x600005c8
//   REG 0x600005e8
//   REG 0x60000710
//   calls/refs chip6_phy_init_ctrl
//   calls/refs g_phyFuns
//   calls/refs ets_delay_us
void pm_set_sleep_cycles(void) { /* reconstruct from ASM */ }

// pm_sleep_opt  (obj/phy_sleep.o.dis)
//   REG 0x60000718
//   REG 0x600007a8
//   calls/refs ets_delay_us
void pm_sleep_opt(void) { /* reconstruct from ASM */ }

// pm_wakeup_opt  (obj/phy_sleep.o.dis)
//   calls/refs chip_version
void pm_wakeup_opt(void) { /* reconstruct from ASM */ }

// get_chip_version  (obj/phy_sleep.o.dis)
//   calls/refs chip6_phy_init_ctrl
//   calls/refs get_chip_version
//   calls/refs pm_sleep_opt
void get_chip_version(void) { /* reconstruct from ASM */ }

// pm_sleep_opt_bb_off  (obj/phy_sleep.o.dis)
//   calls/refs get_chip_version
//   calls/refs pm_sleep_opt
//   calls/refs chip6_phy_init_ctrl
void pm_sleep_opt_bb_off(void) { /* reconstruct from ASM */ }

// pm_sleep_opt_bb_on  (obj/phy_sleep.o.dis)
//   REG 0x6000070c
//   calls/refs get_chip_version
//   calls/refs pm_sleep_opt
void pm_sleep_opt_bb_on(void) { /* reconstruct from ASM */ }

// pm_set_pll_xtal_wait_time  (obj/phy_sleep.o.dis)
//   calls/refs get_chip_version
void pm_set_pll_xtal_wait_time(void) { /* reconstruct from ASM */ }

// pm_prepare_to_sleep  (obj/phy_sleep.o.dis)
//   REG 0x60000318
//   REG 0x60000b58
//   REG 0x60000b3c
void pm_prepare_to_sleep(void) { /* reconstruct from ASM */ }

// pm_sdio_nidle  (obj/phy_sleep.o.dis)
//   REG 0x60000728
//   calls/refs software_slp_reject
//   calls/refs hardware_reject
void pm_sdio_nidle(void) { /* reconstruct from ASM */ }

// pm_wait4wakeup  (obj/phy_sleep.o.dis)
//   REG 0x60000710
//   REG 0x60000744
//   REG 0x60000700
//   REG 0x600005c8
void pm_wait4wakeup(void) { /* reconstruct from ASM */ }

// pm_open_rf  (obj/phy_sleep.o.dis)
void pm_open_rf(void) { /* reconstruct from ASM */ }

// pm_sleep_set_mac  (obj/phy_sleep.o.dis)
//   calls/refs os_delay_us
void pm_sleep_set_mac(void) { /* reconstruct from ASM */ }

// pm_check_mac_idle  (obj/phy_sleep.o.dis)
//   REG 0x60000814
//   REG 0x60000834
//   calls/refs os_delay_us
//   calls/refs chip6_phy_init_ctrl
//   calls/refs gpio_output_set
void pm_check_mac_idle(void) { /* reconstruct from ASM */ }

// pm_set_sleep_btco  (obj/phy_sleep.o.dis)
//   REG 0x60000814
//   REG 0x60000834
//   calls/refs gpio_output_set
//   calls/refs chip6_phy_init_ctrl
void pm_set_sleep_btco(void) { /* reconstruct from ASM */ }

// pm_set_wakeup_btco  (obj/phy_sleep.o.dis)
//   calls/refs gpio_output_set
//   calls/refs .rodata
void pm_set_wakeup_btco(void) { /* reconstruct from ASM */ }

// pm_unmask_bt  (obj/phy_sleep.o.dis)
//   calls/refs chip6_phy_init_ctrl
//   calls/refs pm_unmask_bt
void pm_unmask_bt(void) { /* reconstruct from ASM */ }

// pm_set_wakeup_mac  (obj/phy_sleep.o.dis)
//   REG 0x60000d40
//   REG 0x60009b08
//   REG 0x60009b60
//   REG 0x60009a34
//   calls/refs pm_unmask_bt
//   calls/refs sleep_wake_bbpll
//   calls/refs software_slp_reject
//   calls/refs hardware_reject
//   calls/refs g_phyFuns
//   calls/refs chip6_sleep_params
//   calls/refs adc_rand_noise
//   calls/refs SDIO_slp_reject
//   calls/refs periodic_cal_flag
//   calls/refs periodic_cal_sat
//   calls/refs sleep_mode_flag
//   calls/refs change_bbpll160
void pm_set_wakeup_mac(void) { /* reconstruct from ASM */ }

// pm_wakeup_init  (obj/phy_sleep.o.dis)
//   calls/refs change_bbpll160
//   calls/refs sleep_set_rxpbus
//   calls/refs pm_open_rf
//   calls/refs phy_wakeup_rf
//   calls/refs ets_delay_us
//   calls/refs get_adc_rand
//   calls/refs pm_set_wakeup_btco
//   calls/refs pm_set_wakeup_mac
//   calls/refs lslp_mem_opt_8266
void pm_wakeup_init(void) { /* reconstruct from ASM */ }

// chg_lslp_mem_opt_8266  (obj/phy_sleep.o.dis)
//   REG 0x60000740
//   REG 0x60000744
//   REG 0x60000700
//   REG 0x60000710
void chg_lslp_mem_opt_8266(void) { /* reconstruct from ASM */ }

// sleep_opt_8266  (obj/phy_sleep.o.dis)
//   REG 0x60000740
//   REG 0x60000744
//   REG 0x60000700
//   REG 0x60000710
//   calls/refs get_chip_version
void sleep_opt_8266(void) { /* reconstruct from ASM */ }

// sleep_opt_bb_on_8266  (obj/phy_sleep.o.dis)
//   REG 0x60000724
//   REG 0x60000708
//   REG 0x60000700
//   REG 0x60000704
//   REG 0x6000070c
//   REG 0x60000710
//   REG 0x60000718
//   REG 0x60000720
//   REG 0x60000740
//   REG 0x60000744
//   REG 0x60000748
//   REG 0x6000074c
//   REG 0x60000758
//   REG 0x6000075c
//   REG 0x60000760
//   REG 0x60000764
//   REG 0x60000768
//   REG 0x60000774
//   REG 0x60000780
//   REG 0x60000790
//   REG 0x60000794
//   REG 0x60000798
//   REG 0x6000079c
//   REG 0x600007a0
//   REG 0x600007a8
//   REG 0x600007ac
//   REG 0x600007b0
//   REG 0x600007b4
//   calls/refs get_chip_version
//   calls/refs sleep_opt_bb_on_8266
//   calls/refs pm_wakeup_opt
//   calls/refs pm_set_pll_xtal_wait_time
//   calls/refs pm_set_sleep_cycles
//   calls/refs pm_wait4wakeup
void sleep_opt_bb_on_8266(void) { /* reconstruct from ASM */ }

// sleep_reset_analog_rtcreg_8266  (obj/phy_sleep.o.dis)
//   REG 0x6000036c
//   calls/refs sleep_opt_bb_on_8266
//   calls/refs pm_wakeup_opt
//   calls/refs pm_set_pll_xtal_wait_time
//   calls/refs pm_set_sleep_cycles
//   calls/refs pm_wait4wakeup
//   calls/refs rtc_cali_trig_en
void sleep_reset_analog_rtcreg_8266(void) { /* reconstruct from ASM */ }

// pm_rtc_clock_cali_trig  (obj/phy_sleep.o.dis)
//   REG 0x6000036c
//   REG 0x60000370
//   calls/refs rtc_cali_trig_en
//   calls/refs chip6_phy_init_ctrl
//   calls/refs ets_delay_us
//   calls/refs __udivsi3
void pm_rtc_clock_cali_trig(void) { /* reconstruct from ASM */ }

// pm_rtc_clock_cali  (obj/phy_sleep.o.dis)
//   REG 0x60000724
//   REG 0x60000d40
//   REG 0x60000708
//   REG 0x60000728
//   calls/refs ets_delay_us
//   calls/refs __udivsi3
//   calls/refs lslp_mem_opt_8266
//   calls/refs SDIO_slp_reject
//   calls/refs periodic_cal_flag
//   calls/refs periodic_cal_sat
//   calls/refs software_slp_reject
//   calls/refs bbpll_cal_flag
//   calls/refs hardware_reject
//   calls/refs pm_sdio_nidle
void pm_rtc_clock_cali(void) { /* reconstruct from ASM */ }

// pm_goto_sleep  (obj/phy_sleep.o.dis)
//   REG 0x60009b08
//   REG 0x60000594
//   calls/refs pm_sdio_nidle
//   calls/refs ets_delay_us
//   calls/refs sleep_wake_bbpll
//   calls/refs sleep_mode_flag
//   calls/refs chip6_phy_init_ctrl
//   calls/refs g_phyFuns
//   calls/refs noise_check_loop
//   calls/refs pm_set_pll_xtal_wait_time
//   calls/refs pm_sleep_opt_bb_off
//   calls/refs pm_sleep_opt_bb_on
//   calls/refs pm_set_sleep_btco
//   calls/refs pm_sleep_set_mac
void pm_goto_sleep(void) { /* reconstruct from ASM */ }

// pm_set_sleep_mode  (obj/phy_sleep.o.dis)
//   calls/refs noise_check_loop
//   calls/refs pm_set_pll_xtal_wait_time
//   calls/refs pm_sleep_opt_bb_off
//   calls/refs pm_sleep_opt_bb_on
//   calls/refs pm_set_sleep_btco
//   calls/refs pm_sleep_set_mac
//   calls/refs pm_check_mac_idle
void pm_set_sleep_mode(void) { /* reconstruct from ASM */ }

// clockgate_watchdog  (obj/phy_sleep.o.dis)
void clockgate_watchdog(void) { /* reconstruct from ASM */ }

// change_bbpll160_sleep  (obj/rtc_clock.o.dis)
//   calls/refs pm_set_sleep_cycles
//   calls/refs pm_wakeup_opt
//   calls/refs ets_delay_us
//   calls/refs pm_wait4wakeup
//   calls/refs chip6_phy_init_ctrl
//   calls/refs get_chip_version
//   calls/refs change_bbpll160_sleep
void change_bbpll160_sleep(void) { /* reconstruct from ASM */ }

// change_bbpll160  (obj/rtc_clock.o.dis)
//   REG 0x60000d40
//   REG 0x60000318
//   REG 0x60000820
//   calls/refs get_chip_version
//   calls/refs change_bbpll160_sleep
//   calls/refs chip6_phy_init_ctrl
//   calls/refs chip6_sleep_params
//   calls/refs Uart_Init
//   calls/refs uart_buff_switch
void change_bbpll160(void) { /* reconstruct from ASM */ }

// set_crystal_uart  (obj/rtc_clock.o.dis)
//   calls/refs change_bbpll160_sleep
//   calls/refs Uart_Init
//   calls/refs uart_buff_switch
//   calls/refs set_crystal_uart
void set_crystal_uart(void) { /* reconstruct from ASM */ }

// rtc_set_cpu_80m  (obj/rtc_clock.o.dis)
//   calls/refs set_crystal_uart
void rtc_set_cpu_80m(void) { /* reconstruct from ASM */ }

// ===== Register function guesses from function names =====
// 0x60000594 PbusCmd, 0x600005a0 PbusStat: internal PHY bus command/status
// 0x600005c8 RetuneControl: frequency retune field
// 0x60000710: used in rom_pbus_xpd_tx_on__low_gain, likely TX power-down/gain control
// 0x60000d50/0x60000d5c: rom_linear_to_db, power measurement conversion registers
// 0x60009b08 RxCtrl: receive stop/control bit
// 0x60009b60/0x60009b64: RX IQ mismatch / FM SAR readout
// 0x600098a0: rom_set_channel_freq, channel frequency register
// 0x60009b4c: phy_close_rf, RF close/power control
// Guess only until each function logic is reconstructed and hardware-tested.
