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

#ifndef PLACA_H
#define PLACA_H

/* === Headers files inclusions ================================================================ */

/* === Cabecera C++ ============================================================================ */

#ifdef __cplusplus
extern "C" {
#endif

/* === Public macros definitions =============================================================== */

#define LED_ROJO       1 /**< Numero de terminal que controla el led rojo */
#define LED_AZUL       2 /**< Numero de terminal que controla el led azul */
#define LED_VERDE      3 /**< Numero de terminal que controla el led verde */

#define TECLA_CANCELAR 10 /**< Terminal de GPIOB de la tecla cancelar */
#define TECLA_ACEPTAR  11 /**< Terminal de GPIOB de la tecla aceptar */

/* === Public data type declarations =========================================================== */

/* === Public variable declarations ============================================================ */

/* === Public function declarations ============================================================ */

/**
 * @brief Configura los relojes, los leds y las teclas de la placa
 */
void configurar_placa(void);

/**
 * @brief Pone un valor alto en un terminal del GPIOA para prender un led
 *
 * @param terminal Numero del terminal del puerto GPIO que controla al led
 */
void prender_salida(unsigned int terminal);

/**
 * @brief Pone un valor bajo en un terminal del GPIOA para apagar un led
 *
 * @param terminal Numero del terminal del puerto GPIO que controla al led
 */
void apagar_salida(unsigned int terminal);

/**
 * @brief Invierte el valor de un terminal del GPIOA para cambiar el estado de un led
 *
 * @param terminal Numero del terminal del puerto GPIO que controla al led
 */
void cambiar_salida(unsigned int terminal);

/**
 * @brief Retorna el estado de una tecla conectada a un terminal del GPIOB
 *
 * @param terminal Numero del terminal del puerto GPIO al que esta conectado la tecla
 * @return unsigned int Un valor distinto de cero si la tecla esta presionada
 */
unsigned int leer_entrada(unsigned int terminal);

/* === Close conditional code ================================================================== */

#ifdef __cplusplus
}
#endif

#endif /* PLACA_H */

/* === End of file ============================================================================= */
