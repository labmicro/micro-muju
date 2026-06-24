/************************************************************************************************
Copyright (c) 2022-2023, Laboratorio de Microprocesadores
Facultad de Ciencias Exactas y Tecnología, Universidad Nacional de Tucumán
https://www.microprocesadores.unt.edu.ar/

Copyright (c) 2022-2023, Esteban Volentini <evolentini@herrera.unt.edu.ar>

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

/** \brief Hello World sample application
 **
 ** \addtogroup samples Samples
 ** \brief Samples applications with MUJU Framwork
 ** @{ */

/* === Headers files inclusions =============================================================== */

#include "riscv_encoding.h"
#include <gd32vf103.h>

/* === Macros definitions ====================================================================== */

#define TECLA_ACEPTAR  11
#define TECLA_CANCELAR 10
#define TECLAS_MASCARA BIT(TECLA_ACEPTAR) | BIT(TECLA_CANCELAR)

#define LED_ROJO       1
#define LED_AZUL       2
#define LED_VERDE      3
#define LEDS_MASCARA   BIT(LED_ROJO) | BIT(LED_VERDE) | BIT(LED_AZUL)

/* === Private data type declarations ========================================================== */

/* === Private variable declarations =========================================================== */

/* === Private function declarations =========================================================== */

/* === Public variable definitions ============================================================= */

/* === Private variable definitions ============================================================ */

/* === Private function implementation ========================================================= */

void led_toggle(uint32_t terminal) {
    if (gpio_output_bit_get(GPIOA, terminal)) {
        gpio_bit_reset(GPIOA, terminal);
    } else {
        gpio_bit_set(GPIOA, terminal);
    }
}

/* === Public function implementation ========================================================== */

// Rutina para atender los errores en tiempo de ejecución
__attribute__((interrupt("machine"))) void trap_entry(void) {
    volatile uint32_t causa = read_csr(mcause);

    if (causa == CAUSE_USER_ECALL) {
        // Prender un led avisando del system call
        asm volatile("jalr %0" : : "r"(led_toggle));

    } else if (causa == CAUSE_ILLEGAL_INSTRUCTION) {
        // Prender un led avisando del system call
        led_toggle(BIT(LED_ROJO));
    }

    // Continuar la ejecución con la instrucción siguiente
    write_csr(mepc, read_csr(mepc) + 4);
}

uintptr_t handle_trap(uintptr_t mcause, uintptr_t sp) {
}

void user_main(void) {
    bool anterior[2], actual[2];
    while (1) {
        actual[0] = gpio_input_bit_get(GPIOB, BIT(TECLA_ACEPTAR));
        // Si se presiona una tecla en particular
        if (actual[0] && !anterior[0]) {
            register unsigned long a0 __asm__("a0") = BIT(LED_AZUL);
            asm volatile("ecall");
        }
        anterior[0] = actual[0];

        actual[1] = gpio_input_bit_get(GPIOB, BIT(TECLA_CANCELAR));
        // Si se presiona una tecla en particular
        if (actual[1] && !anterior[1]) {
            // Generar un error por instrucción inválida
            // asm(".word 0xFFFFFFFF");
            // write_csr(mtvec, error_handler);
            register uint32_t a0 __asm__("a0") = BIT(LED_VERDE);
            asm volatile("ecall");
        }
        anterior[1] = actual[1];
    }
}

// Programa principal
int main(void) {
    // Configurar el hardware de la placa
    rcu_periph_clock_enable(RCU_GPIOB);
    gpio_init(GPIOB, GPIO_MODE_IN_FLOATING, GPIO_OSPEED_50MHZ, TECLAS_MASCARA);

    rcu_periph_clock_enable(RCU_GPIOA);
    gpio_init(GPIOA, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, LEDS_MASCARA);

    // Definir el punto de entrada a la rutina de error
    write_csr(mepc, user_main);
    clear_csr(mstatus, MSTATUS_MPP);
    asm("mret");

    return 0;
}

/* === End of documentation ==================================================================== */

/** @} End of module definition for doxygen */
