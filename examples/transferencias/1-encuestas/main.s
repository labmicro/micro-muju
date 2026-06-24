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

# ================================================================================================
# Declaraciones con las direcciones de los puertos de los dispositivos GPIO
# ================================================================================================
    .equ     TIMER1_BASE, 0x00000000U # Dirección base del temporizador 1
    .equ     TIMER_INTF, 0x10         # Registro de estado con las banderas de eventos
    .equ     TIMER_CH3CV, 0x40        # Registro de valor del canal 3

    .equ     TIMER_CH3IF, 0x10        # Registro de estado con las banderas de eventos
    .equ     CSR_MCYCLE, 0xB00        # Registro de ciclo del procesador

# ================================================================================================
# Función principal que se ejecuta justo al completar el reset
# ================================================================================================
    .section .init
    .global  _start
    .type    _start,@function

_start:
    la       t0,TIMER1_BASE           # Se apunta a la base del temporizador 0x0A -> 0x0E = 4T
    csrw     CSR_MCYCLE, zero         # Se borra el contador de ciclos para mediciones
lazo:
    lw       t1,TIMER_INTF(t0)        # Se carga el registro de estado INTF 0x0E -> 0x13 = 5T
    andi     t1,t1,TIMER_CH3IF        # Se verifica la bandera del canal 3 0x13 -> 0x18 = 5T
### beqz t1,lazo # Si no está seteada, se espera
    bnez     t1,lazo                  # Si no está seteada, se espera 0x18 -> 0x21 = 9T
    sw       zero,TIMER_INTF(t0)      # Se limpia la bandera de evento 0x21 -> 0x26 = 5T

    lw       t1,TIMER_CH3CV(t0)       # Se lee el dato del canal 3 0x26 -> 0x2B = 5T
    sw       t1,0(a0)                 # Se almacena el dato en el bloque 0x2B -> 0x30 = 5T
    addi     a0,a0,4                  # Se avanza al siguiente dato del bloque 0x30 -> 0x35 = 5T
    addi     a1,a1,-1                 # Se decrementa la cantidad de datos a leer 0x30 -> 0x35 = 5T
### bnez a1,lazo # Si quedan datos, se repite el proceso
    beqz     a1,lazo                  # Si quedan datos, se repite el proceso 0x35 -> 0x39 = 4T
    j        lazo

##################################################################################################
# ATENCION!!! Para compilar este proyecto se debe insertar en el archivo proyecto.mk
# una linea que defina la variable NAKED = YES antes de la definición de la variable PROYECTO
##################################################################################################
