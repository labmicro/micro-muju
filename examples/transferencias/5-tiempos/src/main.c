/************************************************************************************************
Copyright (c) 2026, Laboratorio de Microprocesadores
Facultad de Ciencias Exactas y Tecnología, Universidad Nacional de Tucumán
https://www.microprocesadores.unt.edu.ar/

Copyright (c) 2026, Esteban Volentini <evolentini@herrera.unt.edu.ar>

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

/** \brief Comparacion de tiempos de copia de memoria: lazo, memcpy y DMA
 **
 ** \addtogroup samples Samples
 ** \brief Samples applications with MUJU Framework
 ** @{ */

/* === Headers files inclusions =============================================================== */

#include "bsp.h"
#include "systick.h"
#include "n200_func.h"

#include <string.h>

/* === Macros definitions ====================================================================== */

#define BLOQUE_TAMANO 4096 /**< Tamano del bloque de memoria a copiar, en bytes */
#define TIEMPO_MAXIMO 9999 /**< Valor maximo representable en la pantalla de 4 digitos */

/* === Private data type declarations ========================================================== */

/* === Private variable declarations =========================================================== */

static uint8_t origen[BLOQUE_TAMANO] __attribute__((aligned(4)));
static uint8_t destino[BLOQUE_TAMANO] __attribute__((aligned(4)));

/* === Private function declarations =========================================================== */

static uint32_t TicksAMicrosegundos(uint32_t ticks);

static uint32_t CopiarConLazo(void);

static uint32_t CopiarConMemcpy(void);

static uint32_t CopiarConDma(void);

/* === Public variable definitions ============================================================= */

/* === Private variable definitions ============================================================ */

/* === Private function implementation ========================================================= */

static uint32_t TicksAMicrosegundos(uint32_t ticks) {
    uint32_t us = (uint32_t)(((uint64_t)ticks * 1000000U) / TIMER_FREQ);

    if (us > TIEMPO_MAXIMO) {
        us = TIEMPO_MAXIMO;
    }
    return us;
}

static uint32_t CopiarConLazo(void) {
    uint32_t indice;
    uint32_t inicio;
    uint32_t ticks;

    inicio = mtime_lo();
    for (indice = 0; indice < BLOQUE_TAMANO; indice++) {
        destino[indice] = origen[indice];
    }
    ticks = mtime_lo() - inicio;

    return TicksAMicrosegundos(ticks);
}

static uint32_t CopiarConMemcpy(void) {
    uint32_t inicio;
    uint32_t ticks;

    inicio = mtime_lo();
    memcpy(destino, origen, BLOQUE_TAMANO);
    ticks = mtime_lo() - inicio;

    return TicksAMicrosegundos(ticks);
}

static uint32_t CopiarConDmaByte(void) {
    dma_parameter_struct dma_config;
    uint32_t inicio;
    uint32_t ticks;

    dma_channel_disable(DMA0, DMA_CH0);
    dma_deinit(DMA0, DMA_CH0);
    dma_struct_para_init(&dma_config);

    dma_config.direction = DMA_PERIPHERAL_TO_MEMORY;
    dma_config.memory_addr = (uint32_t)destino;
    dma_config.memory_inc = DMA_MEMORY_INCREASE_ENABLE;
    dma_config.memory_width = DMA_MEMORY_WIDTH_8BIT;
    dma_config.number = BLOQUE_TAMANO;
    dma_config.periph_addr = (uint32_t)origen;
    dma_config.periph_inc = DMA_PERIPH_INCREASE_ENABLE;
    dma_config.periph_width = DMA_PERIPHERAL_WIDTH_8BIT;
    dma_config.priority = DMA_PRIORITY_ULTRA_HIGH;
    dma_init(DMA0, DMA_CH0, &dma_config);

    dma_circulation_disable(DMA0, DMA_CH0);
    dma_memory_to_memory_enable(DMA0, DMA_CH0);
    dma_flag_clear(DMA0, DMA_CH0, DMA_FLAG_FTF | DMA_FLAG_HTF | DMA_FLAG_ERR);

    inicio = mtime_lo();
    dma_channel_enable(DMA0, DMA_CH0);
    while (dma_flag_get(DMA0, DMA_CH0, DMA_FLAG_FTF) == RESET) {
        if (dma_flag_get(DMA0, DMA_CH0, DMA_FLAG_ERR) == SET) {
            break;
        }
    }
    ticks = mtime_lo() - inicio;

    dma_channel_disable(DMA0, DMA_CH0);
    return TicksAMicrosegundos(ticks);
}

static uint32_t CopiarConDmaWord(void) {
    dma_parameter_struct dma_config;
    uint32_t inicio;
    uint32_t ticks;

    dma_channel_disable(DMA0, DMA_CH0);
    dma_deinit(DMA0, DMA_CH0);
    dma_struct_para_init(&dma_config);

    dma_config.direction = DMA_PERIPHERAL_TO_MEMORY;
    dma_config.memory_addr = (uint32_t)destino;
    dma_config.memory_inc = DMA_MEMORY_INCREASE_ENABLE;
    dma_config.memory_width = DMA_MEMORY_WIDTH_32BIT;
    dma_config.number = BLOQUE_TAMANO / 4;
    dma_config.periph_addr = (uint32_t)origen;
    dma_config.periph_inc = DMA_PERIPH_INCREASE_ENABLE;
    dma_config.periph_width = DMA_PERIPHERAL_WIDTH_32BIT;
    dma_config.priority = DMA_PRIORITY_ULTRA_HIGH;
    dma_init(DMA0, DMA_CH0, &dma_config);

    dma_circulation_disable(DMA0, DMA_CH0);
    dma_memory_to_memory_enable(DMA0, DMA_CH0);
    dma_flag_clear(DMA0, DMA_CH0, DMA_FLAG_FTF | DMA_FLAG_HTF | DMA_FLAG_ERR);

    inicio = mtime_lo();
    dma_channel_enable(DMA0, DMA_CH0);
    while (dma_flag_get(DMA0, DMA_CH0, DMA_FLAG_FTF) == RESET) {
        if (dma_flag_get(DMA0, DMA_CH0, DMA_FLAG_ERR) == SET) {
            break;
        }
    }
    ticks = mtime_lo() - inicio;

    dma_channel_disable(DMA0, DMA_CH0);
    return TicksAMicrosegundos(ticks);
}

/* === Public function implementation ========================================================== */

int main(void) {
    uint32_t indice;
    uint32_t contador = 0;
    uint32_t tiempo = 0;
    board_t board;

    board = BoardCreate();

    rcu_periph_clock_enable(RCU_DMA0);

    for (indice = 0; indice < BLOQUE_TAMANO; indice++) {
        origen[indice] = (uint8_t)indice;
    }

    DisplayWriteValue(board->display, tiempo);

    while (1) {
        contador = (contador + 1) % 50;
        if (contador == 0) {
            if (KeyboardScan(board->functions)) {
                if (KeyboardChangeToPressed(board->functions, TECLA_F1)) {
                    tiempo = CopiarConLazo();
                }
                if (KeyboardChangeToPressed(board->functions, TECLA_F2)) {
                    tiempo = CopiarConMemcpy();
                }
                if (KeyboardChangeToPressed(board->functions, TECLA_F3)) {
                    tiempo = CopiarConDmaByte();
                }
                if (KeyboardChangeToPressed(board->functions, TECLA_F4)) {
                    tiempo = CopiarConDmaWord();
                }
                DisplayWriteValue(board->display, tiempo);
            }
        }

        DisplayRefresh(board->display);
        delay_1ms(5);
    }

    return 0;
}

/* === End of documentation ==================================================================== */

/** @} End of module definition for doxygen */
