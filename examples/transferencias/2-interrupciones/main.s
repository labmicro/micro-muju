##################################################################################################
# Copyright (c) 2025, Laboratorio de Microprocesadores
# Facultad de Ciencias Exactas y Tecnología, Universidad Nacional de Tucumán
# https: //www.microprocesadores.unt.edu.ar/
#
# Copyright (c) 2025, Esteban Volentini <evolentini@herrera.unt.edu.ar>
#
# Permission is hereby granted, free of charge, to any person obtaining a copy of this software and
# associated documentation files (the "Software"), to deal in the Software without restriction,
# including without limitation the rights to use, copy, modify, merge, publish, distribute,
# sublicense, and/or sell copies of the Software, and to permit persons to whom the Software is
# furnished to do so, subject to the following conditions:
#
# The above copyright notice and this permission notice shall be included in all copies or substantial
# portions of the Software.
#
# THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING BUT
# NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND
# NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES
# OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN
# CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
#
# SPDX-License-Identifier: MIT
##################################################################################################

    .data
bloque:
    .space  42                          # Bloque de datos para almacenar las capturas
contador:
    .word   8                           # Contador de datos a leer

# ================================================================================================
# Declaraciones con las direcciones de los puertos de los dispositivos temporizadores
# ================================================================================================
    .equ    TIMER1_BASE, 0x40000000     # Dirección base del dispositivo TIMER1
    .equ    TIMER2_BASE, 0x40000400     # Dirección base del dispositivo TIMER2
    .equ    TIMER3_BASE, 0x40000800     # Dirección base del dispositivo TIMER3
    .equ    TIMER4_BASE, 0x40000C00     # Dirección base del dispositivo TIMER4

    .equ    TIMER_CTL0, 0x00            # Primer registro de control
    .equ    TIMER_CTL1, 0x04            # Segundo registro de control
    .equ    TIMER_SMCFG, 0x08           # Registro de configuración de modo de sincronización
    .equ    TIMER_DMAINTEN, 0x0C        # Registro de habilitación de interrupciones
    .equ    TIMER_INTF, 0x10            # Registro de estado con las banderas de eventos
    .equ    TIMER_SWEVG, 0x14           # Registro de generación de eventos por software
    .equ    TIMER_CHCTL0, 0x18          # Registro de control del canal 0 y 1
    .equ    TIMER_CHCTL1, 0x1C          # Registro de control del canal 2 y 3
    .equ    TIMER_CHCTL2, 0x20          # Registro de control polaridad y terminales

    .equ    TIMER_CNT, 0x24             # Registro del contador
    .equ    TIMER_PSC, 0x28             # Registro del prescaler
    .equ    TIMER_CAR, 0x2C             # Registro de carga del contador
    .equ    TIMER_CH0CV, 0x34           # Registro de valor del canal 0
    .equ    TIMER_CH1CV, 0x38           # Registro de valor del canal 1
    .equ    TIMER_CH2CV, 0x3C           # Registro de valor del canal 2
    .equ    TIMER_CH3CV, 0x40           # Registro de valor del canal 3

    .equ    TIMER1_IRQn, 47             # Interrupción del temporizador 1


# ================================================================================================
# Función principal que se ejecuta justo al completar el reset
# ================================================================================================
    .text
    .global TIMER1_IRQHandler
    .type   TIMER1_IRQHandler,@function

TIMER1_IRQHandler:
    addi    sp,sp,16                    # Se reserva espacio en la pila para los regisrtros callee-saved
    sw      t0,0(sp)                    # Se salva el registro t0
    sw      t1,4(sp)                    # Se salva el registro t1
    sw      t2,8(sp)                    # Se salva el registro t2
    sw      t3,12(sp)                   # Se salva el registro t3

    la      t0,TIMER1_BASE              # Se apunta a la base del temporizador 0x0A -> 0x0E = 4T
    lw      t1,TIMER_CH3CV(t0)          # Se lee el dato del canal 3 0x26 -> 0x2B = 5T
    la      t2,bloque                   # Se carga la dirección del puntero al bloque de datos
    lw      t3,0(t2)                    # Se carga el puntero al del bloque de datos
    sw      t1,0(t3)                    # Se almacena el dato en el bloque 0x2B -> 0x30 = 5T
    addi    t3,t3,4                     # Se avanza al siguiente dato del bloque 0x30 -> 0x35 = 5T
    sw      t3,0(t2)                    # Se actualiza el puntero en memoria 0x35 -> 0x3A = 5T

    la      t2,contador                 # Se carga la dirección del contadror bloque de datos
    lw      t3,0(t2)                    # Se carga el contador del bloque de datos
    addi    t3,t3,-1                    # Se decrementa la cantidad de datos a leer 0x30 -> 0x35 = 5T
    sw      t3,0(t2)                    # Se actualiza el puntero en memoria 0x35 -> 0x3A = 5T

    lw      t0,0(sp)                    # Se restaura el registro t0
    lw      t1,4(sp)                    # Se restaura el registro t1
    lw      t2,8(sp)                    # Se restaura el registro t2
    lw      t3,12(sp)                   # Se restaura el registro t3
    addi    sp,sp,16                    # Se libera el espacio en la pila reservado para registros

    mret

# ================================================================================================
# Función principal que se ejecuta justo al completar el reset
# ================================================================================================
    .text
    .globl  _start
    .type   _start,@function
_start:
    la      gp, __global_pointer$
    la      sp, _sp

    jal     configurar_placa            # Configura el hardware de la placa
    jal     eclic_mode_enable           # Habilita el ECLIC para las interrupciones
    jal     interrupts_enable           # Habilita las interrupciones del procesador

    la      t0,TIMER1_BASE              # Se apunta a la base del temporizador 1
    li      t1,0xFFFF                   # Valor para el registro CAR: carga máxima
    sw      t1,TIMER_CAR(t0)            # Se escribe el valor en el registro CAR

    li      t1,0x1000                   # Captura por flanco desdendente en canal 3
    sw      t1,TIMER_CHCTL2(t0)         # Se escribe el valor en el registro CTL2

    li      t1,0x0010                   # Se habilita la interrupción en el canal 3
    sw      t1,TIMER_DMAINTEN(t0)       # Se escribe el valor en el registro DMAINTEN

    li      t1,0x0001                   # Se habilita el temporizador 1
    sw      t1,TIMER_CTL0(t0)           # Se escribe el valor en el registro CTL0


    li      a0, TIMER1_IRQn             # Selecciona la interrupcion a configurar
    jal     eclic_enable_vectored       # Habilita el modo vectorizado en el eclic
    jal     eclic_enable_interrupt      # Habilita la interrupcion en el eclic

main_loop:
    wfi                                 # Espera una interupcion
    j       main_loop                   # Repite el lazo si la tecla no esta apretada


##################################################################################################
# ATENCION!!! Para compilar este proyecto se debe insertar en el archivo proyecto.mk
# una linea que defina la variable NAKED = YES antes de la definición de la variable PROYECTO
##################################################################################################
