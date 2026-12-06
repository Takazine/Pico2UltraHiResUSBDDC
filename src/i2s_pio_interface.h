/*
* Copyright (c) 2025 ArqAlice 
* Modified for RP2040 by Takazine 2026
* Assisted by GitHub Copilot
* 
* Released under the MIT license
* https://opensource.org/licenses/mit-license.php
*/

#ifndef _I2S_PIO_INTERFACE_H_
#define _I2S_PIO_INTERFACE_H_

#include "hardware/pio.h"
#include "i2s.pio.h"
#include "hardware/clocks.h"

extern void I2S_16bit_program_init(PIO pio, uint sm, uint data_pin, uint sideset_base, uint freq, pio_sm_config *sm_config_out, uint *offset_out);
extern void I2S_32bit_program_init(PIO pio, uint sm, uint data_pin, uint sideset_base, uint freq, pio_sm_config *sm_config_out, uint *offset_out);
extern void I2S_32bit_inv_program_init(PIO pio, uint sm, uint data_pin, uint sideset_base, uint freq, pio_sm_config *sm_config_out, uint *offset_out);
extern void I2S_freq_init(PIO pio, uint sm, pio_sm_config *sm_config, uint offset);
extern void I2S_MCLK_program_init(PIO pio, uint sm, uint pin, const pio_sm_config *i2s_sm_config, uint32_t mclk_multiple, pio_sm_config *sm_config_out);
extern void I2S_MCLK_freq_init(PIO pio, uint sm, pio_sm_config *sm_config, const pio_sm_config *i2s_sm_config, uint32_t mclk_multiple);

#endif /* _I2S_PIO_INTERFACE_H_ */