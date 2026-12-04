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

#include <gd32vf103.h>

/* === Macros definitions ====================================================================== */

/* === Private data type declarations ========================================================== */

/* === Private variable declarations =========================================================== */

/* === Private function declarations =========================================================== */

/* === Public variable definitions ============================================================= */

/* === Private variable definitions ============================================================ */

/* === Private function implementation ========================================================= */

/* === Public function implementation ========================================================== */

int main(void) {
    static const char origen[] =
        "Lorem ipsum dolor sit amet, consectetur adipiscing elit. Donec eros lectus, porttitor nec "
        "semper vitae, lobortis sed tellus. Donec ultrices porttitor purus, in facilisis mauris "
        "malesuada pellentesque. Vestibulum venenatis, sem ac facilisis imperdiet, est nisl "
        "rhoncus lectus, id fermentum odio nisl lacinia leo. Nullam in libero ante. In a elit "
        "mauris. Pellentesque eu elementum eros. Donec pretium id arcu porttitor placerat. "
        "Suspendisse vel finibus ex, eget mattis nisl. Nunc ullamcorper velit sed dictum vel.";

    static char destino[512];
    dma_parameter_struct dma_config;

    SystemCoreClockUpdate();

    rcu_periph_clock_enable(RCU_GPIOA);
    gpio_init(GPIOA, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_2);

    // Estructura con la configuración de la DMA
    dma_struct_para_init(&dma_config);
    // Cantidad de muestras y dirección de la transferencia
    dma_config.number = sizeof(destino);
    dma_config.direction = DMA_PERIPHERAL_TO_MEMORY;
    dma_config.priority = DMA_PRIORITY_ULTRA_HIGH;
    // Configuración del puntero al bloque de datos destino
    dma_config.memory_addr = (uint32_t)destino;
    dma_config.memory_inc = DMA_MEMORY_INCREASE_ENABLE;
    dma_config.memory_width = DMA_MEMORY_WIDTH_8BIT;
    // Configuración del puntero al bloque de datos origen
    dma_config.periph_addr = (uint32_t)origen;
    dma_config.periph_inc = DMA_PERIPH_INCREASE_ENABLE;
    dma_config.periph_width = DMA_PERIPHERAL_WIDTH_8BIT;

    // Configuración del canal asignado a la transferencia
    rcu_periph_clock_enable(RCU_DMA0);
    dma_init(DMA0, DMA_CH0, &dma_config);

    // Iniciar la transferencia DMA
    bool terminar = false;
    gpio_bit_set(GPIOA, GPIO_PIN_2);
    dma_flag_clear(DMA0, DMA_CH0, DMA_FLAG_FTF | DMA_FLAG_HTF | DMA_FLAG_ERR);
    dma_channel_enable(DMA0, DMA_CH0);

    // Esperar que la transferencia se complete
    while (!terminar) {
        terminar = dma_flag_get(DMA0, DMA_CH0, DMA_FLAG_ERR) == SET;
        if (!terminar) {
            terminar = dma_flag_get(DMA0, DMA_CH0, DMA_FLAG_FTF) == SET;
        }
    }
    while (1) {
        gpio_bit_reset(GPIOA, GPIO_PIN_2);
    }
}

/* === End of file ============================================================================= */
