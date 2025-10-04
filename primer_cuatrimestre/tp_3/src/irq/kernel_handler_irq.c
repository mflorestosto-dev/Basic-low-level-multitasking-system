#include <stdint.h>
#include "../../inc/gic.h"
#include "../../inc/timer.h"
#include "../../inc/scheduler.h"
#include "../../inc/kernel_handler_irq.h"

#define TIMER_IRQ 0x24

extern uint32_t *tarea_sp;

//Si bien no estaba mal como extaba implementando el handler de IRQ, lo que estaba haciendo mal es que no estaba
//restaurando el SP y el SPSR, entonces al volver de la excepcion no volvia al mismo contexto que tenia antes de la excepcion
//y por eso las tareas no funcionaban bien. Ademas, aca estaba actualizando un sp que no era correcto, porque el sp que
//tenia que actualizar era el que estaba en el scheduler.c
__attribute__((section(".kernel_text")))
uint32_t* __kernel_handler_irq(Context* contexto)
{
    _gicc_t *GIC0 = (_gicc_t*)GICC0_ADDR;
    _timer_t *TIMER0 = (_timer_t*)TIMER0_ADDR;
    
    uint32_t id_interrupcion = GIC0->IAR & 0x3FF; // ID de la interrupción activa

    // Guardamos el stack pointer real (usado luego en handlers.s para restaurar contexto)
    tarea_sp = (uint32_t*)(contexto->sp-8);   // SP apuntando a posición real de contexto guardado

    switch (id_interrupcion)
    {
        case TIMER_IRQ:
            TIMER0->Timer1IntClr = 0x01;  // Limpiar interrupción del timer
            tarea_sp = __scheduler();     // Obtener el nuevo stack pointer si hay cambio de tarea
            break;

        default:
            break;
    }

    GIC0->EOIR = id_interrupcion;  // Notificar al GIC fin de interrupción

    return tarea_sp;  // El nuevo SP será usado por handlers.s para restaurar contexto
}
