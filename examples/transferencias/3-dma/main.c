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

#define MUESTRAS  8 /**< Cantidad de capturas a almacenar en el bloque */
#define DMA_CANAL DMA_CH6
#define DMA_IRQ   DMA0_Channel6_IRQn

/* === Private data type declarations ========================================================== */

/* === Private variable declarations =========================================================== */

/* === Private function declarations =========================================================== */

/* === Public variable definitions ============================================================= */

/* === Private variable definitions ============================================================ */

static uint32_t bloque[MUESTRAS];
static volatile bool terminar = false;

/* === Private function implementation ========================================================= */

void DMA0_Channel6_IRQHandler(void) {
    if (dma_interrupt_flag_get(DMA0, DMA_CANAL, DMA_INT_FLAG_FTF)) {
        dma_interrupt_flag_clear(DMA0, DMA_CANAL, DMA_INT_FLAG_G);
        terminar = true;
        apagar_salida(LED_AZUL);
    }
}

/* === Public function implementation ========================================================== */

int main(void) {
    dma_parameter_struct dma_config;

    SystemInit();
    SystemCoreClockUpdate();
    configurar_placa();

    eclic_mode_enable();
    eclic_global_interrupt_enable();

    rcu_periph_clock_enable(RCU_AF);
    rcu_periph_clock_enable(RCU_TIMER1);
    gpio_pin_remap_config(GPIO_TIMER1_PARTIAL_REMAP1, ENABLE);

    timer_internal_clock_config(TIMER1);
    timer_prescaler_config(TIMER1, SystemCoreClock / 100000, TIMER_PSC_RELOAD_NOW);
    timer_autoreload_value_config(TIMER1, 0xFFFF);

    // Control de la tecla Aceptar
    timer_input_capture_config(TIMER1, TIMER_CH_2,
                               &(timer_ic_parameter_struct){
                                   .icpolarity = TIMER_IC_POLARITY_RISING,
                                   .icselection = TIMER_IC_SELECTION_DIRECTTI,
                                   .icprescaler = TIMER_IC_PSC_DIV1,
                                   .icfilter = 15,
                               });

    // Control de la tecla Cancelar
    timer_input_capture_config(TIMER1, TIMER_CH_3,
                               &(timer_ic_parameter_struct){
                                   .icpolarity = TIMER_IC_POLARITY_RISING,
                                   .icselection = TIMER_IC_SELECTION_DIRECTTI,
                                   .icprescaler = TIMER_IC_PSC_DIV1,
                                   .icfilter = 15,
                               });

    rcu_periph_clock_enable(RCU_DMA0);
    dma_deinit(DMA0, DMA_CANAL);
    dma_struct_para_init(&dma_config);
    dma_config.direction = DMA_PERIPHERAL_TO_MEMORY;
    dma_config.memory_addr = (uint32_t)bloque;
    dma_config.memory_inc = DMA_MEMORY_INCREASE_ENABLE;
    dma_config.memory_width = DMA_MEMORY_WIDTH_32BIT;
    dma_config.number = MUESTRAS;
    dma_config.periph_addr = (uint32_t)&TIMER_CH3CV(TIMER1);
    dma_config.periph_inc = DMA_PERIPH_INCREASE_DISABLE;
    dma_config.periph_width = DMA_PERIPHERAL_WIDTH_32BIT;
    dma_config.priority = DMA_PRIORITY_ULTRA_HIGH;
    dma_init(DMA0, DMA_CANAL, &dma_config);
    dma_circulation_disable(DMA0, DMA_CANAL);
    dma_flag_clear(DMA0, DMA_CANAL, DMA_FLAG_FTF | DMA_FLAG_HTF | DMA_FLAG_ERR);
    dma_interrupt_enable(DMA0, DMA_CANAL, DMA_INT_FTF);

    timer_channel_dma_request_source_select(TIMER1, TIMER_DMAREQUEST_CHANNELEVENT);
    timer_dma_enable(TIMER1, TIMER_DMA_CH3D);
    timer_enable(TIMER1);
    timer_interrupt_flag_clear(TIMER1, TIMER_INT_CH2);
    timer_interrupt_flag_clear(TIMER1, TIMER_INT_CH3);

    eclic_irq_enable(DMA_IRQ, 1, 1);
    dma_channel_enable(DMA0, DMA_CANAL);

    prender_salida(LED_AZUL);
    while (!terminar) {
        asm("wfi");
    }

    while (1) {
    }
}

/* === End of file ============================================================================= */
