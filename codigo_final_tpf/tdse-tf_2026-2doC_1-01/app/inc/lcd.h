/*
 * Copyright (c) 2026 Fernandez Luna, Felipe Mateo - Lopez Ruvira, Valentin - Yashnyk, Kira.
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are met:
 *
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 *
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * 3. Neither the name of the copyright holder nor the names of its
 *    contributors may be used to endorse or promote products derived from
 *    this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
 * "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
 * LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS
 * FOR A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE
 * COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT,
 * INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
 * (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
 * SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
 * HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT,
 * STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING
 * IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
 * POSSIBILITY OF SUCH DAMAGE.
 *
 * @author : Fernandez Luna, Felipe Mateo - Lopez Ruvira, Valentin - Yashnyk, Kira
 *           (basado en el template TdSE de Juan Manuel Cruz <jcruz@fi.uba.ar>)
 */

#ifndef LCD_H_
#define LCD_H_

/********************** CPP guard ********************************************/
#ifdef __cplusplus
extern "C" {
#endif

/********************** inclusions *******************************************/
#include <stdint.h>
#include <stdbool.h>

/********************** macros ***********************************************/
/* Comandos HD44780 */
#define LCD_CMD_CLEAR			(0x01)
#define LCD_CMD_LINE_0			(0x80)
#define LCD_CMD_LINE_1			(0xC0)

/********************** typedef **********************************************/

/********************** external data declaration ****************************/

/********************** external functions declaration ***********************/
/* Driver LCD 16x2 HD44780 con backpack I2C PCF8574 (modo 4 bits).
 * lcd_init() es bloqueante (usa HAL_Delay) y solo se llama en la inicializacion.
 * lcd_write_cmd()/lcd_write_data() envian 1 byte (~0.5 ms a 100 kHz).            */
extern bool lcd_init(void);
extern bool lcd_write_cmd(uint8_t cmd);
extern bool lcd_write_data(uint8_t data);

/* Envia un cuarto de un comando o dato: 1 solo byte por I2C (~0.2 ms a 100 kHz).
 * step 0/1 = nibble alto con EN en 1/0, step 2/3 = nibble bajo con EN en 1/0.
 * Hay que mandar siempre los 4 pasos en orden, sin otra escritura al LCD en el medio. */
extern bool lcd_write_step(uint8_t byte, bool is_data, uint32_t step);

/********************** End of CPP guard *************************************/
#ifdef __cplusplus
}
#endif

#endif /* LCD_H_ */

/********************** end of file ******************************************/
