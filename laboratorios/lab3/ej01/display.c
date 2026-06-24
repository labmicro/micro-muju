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

#include "gpio.h"
#include "rcu.h"

/* === Macros definitions ====================================================================== */

#define DIGITOS_PORT   GPIOC
#define DIGITO_D1_PIN  8
#define DIGITO_D2_PIN  9
#define DIGITO_D3_PIN  10
#define DIGITO_D4_PIN  11

#define SEGMENTOS_PORT GPIOC
#define SEGMENTO_A_PIN 0
#define SEGMENTO_B_PIN 1
#define SEGMENTO_C_PIN 2
#define SEGMENTO_D_PIN 3
#define SEGMENTO_E_PIN 4
#define SEGMENTO_F_PIN 5
#define SEGMENTO_G_PIN 7

/* === Private data type declarations ========================================================== */

/* === Private variable declarations =========================================================== */

/* === Private function declarations =========================================================== */

/* === Public variable definitions ============================================================= */

const gpio_pin_t digitos[] = {
    {DIGITOS_PORT, DIGITO_D1_PIN},
    {DIGITOS_PORT, DIGITO_D2_PIN},
    {DIGITOS_PORT, DIGITO_D3_PIN},
    {DIGITOS_PORT, DIGITO_D4_PIN},
};

const gpio_pin_t segmentos[] = {
    {SEGMENTOS_PORT, SEGMENTO_A_PIN}, {SEGMENTOS_PORT, SEGMENTO_B_PIN},
    {SEGMENTOS_PORT, SEGMENTO_C_PIN}, {SEGMENTOS_PORT, SEGMENTO_D_PIN},
    {SEGMENTOS_PORT, SEGMENTO_E_PIN}, {SEGMENTOS_PORT, SEGMENTO_F_PIN},
    {SEGMENTOS_PORT, SEGMENTO_G_PIN},
};

/* === Private variable definitions ============================================================ */

/* === Private function implementation ========================================================= */

/* === Public function implementation ========================================================== */

void configurar_display(void) {
    for (int i = 0; i < sizeof(digitos) / sizeof(digitos[0]); i++) {
        configurar_salida(digitos[i].port, digitos[i].pin);
    }
    for (int i = 0; i < sizeof(segmentos) / sizeof(segmentos[0]); i++) {
        configurar_salida(segmentos[i].port, segmentos[i].pin);
    }
}

/* === End of file ============================================================================= */
