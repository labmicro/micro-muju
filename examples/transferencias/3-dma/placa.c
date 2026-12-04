/************************************************************************************************
Copyright (c) 2025, Laboratorio de Microprocesadores
Facultad de Ciencias Exactas y Tecnología, Universidad Nacional de Tucumán
https://www.microprocesadores.unt.edu.ar/

Copyright (c) 2025, Esteban Volentini <evolentini@herrera.unt.edu.ar>

Permission is hereby granted, free of charge, to any person obtaining a copy of this software and
associated documentation files (the "Software"), to deal in the Software without restriction,
including without limitation the rights to use, copy, modify, merge, publish, distribute,
sublicense, and/or sell copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all copies or substantial
portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING BUT
NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND
NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES
OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN
CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.

SPDX-License-Identifier: MIT
*************************************************************************************************/

/* === Headers files inclusions =============================================================== */

#include "placa.h"
#include <gd32vf103.h>

/* === Macros definitions ====================================================================== */

#define LEDS_MASCARA   (BIT(LED_ROJO) | BIT(LED_AZUL) | BIT(LED_VERDE))
#define TECLAS_MASCARA (BIT(TECLA_ACEPTAR) | BIT(TECLA_CANCELAR))

/* === Private data type declarations ========================================================== */

/* === Private variable declarations =========================================================== */

/* === Private function declarations =========================================================== */

/* === Public variable definitions ============================================================= */

/* === Private variable definitions ============================================================ */

/* === Private function implementation ========================================================= */

/* === Public function implementation ========================================================== */

void configurar_placa(void) {
    SystemInit();
    SystemCoreClockUpdate();

    rcu_periph_clock_enable(RCU_AF);
    rcu_periph_clock_enable(RCU_GPIOA);
    rcu_periph_clock_enable(RCU_GPIOB);
    rcu_periph_clock_enable(RCU_TIMER1);

    gpio_init(GPIOA, GPIO_MODE_OUT_PP, GPIO_OSPEED_2MHZ, LEDS_MASCARA);
    gpio_init(GPIOB, GPIO_MODE_IN_FLOATING, GPIO_OSPEED_50MHZ, TECLAS_MASCARA);
}

void prender_salida(unsigned int terminal) {
    gpio_bit_set(GPIOA, BIT(terminal));
}

void apagar_salida(unsigned int terminal) {
    gpio_bit_reset(GPIOA, BIT(terminal));
}

void cambiar_salida(unsigned int terminal) {
    if (gpio_output_bit_get(GPIOA, BIT(terminal))) {
        gpio_bit_reset(GPIOA, BIT(terminal));
    } else {
        gpio_bit_set(GPIOA, BIT(terminal));
    }
}

unsigned int leer_entrada(unsigned int terminal) {
    return gpio_input_bit_get(GPIOB, BIT(terminal));
}

/* === End of file ============================================================================= */
