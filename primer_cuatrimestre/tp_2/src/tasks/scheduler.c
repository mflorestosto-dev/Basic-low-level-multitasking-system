#include "stdint.h"
#include "../../inc/scheduler.h"
#include "../../inc/tareas.h"

extern global_A, global_B;

extern uint32_t __task_idle_stack_top_irq__, 
                __task_tarea1_stack_top_irq__,
                __task_tarea2_stack_top_irq__, 
                __task_tarea3_stack_top_irq__;

extern uint32_t __task_idle_stack_top_svc__,
                __task_tarea1_stack_top_svc__,
                __task_tarea2_stack_top_svc__,
                __task_tarea3_stack_top_svc__;

extern uint32_t __task_idle_stack_top_sys__,
                __task_tarea1_stack_top_sys__,
                __task_tarea2_stack_top_sys__,
                __task_tarea3_stack_top_sys__;

uint32_t ticks = 0;
uint32_t inicio = TAREA_INICIAL;
uint32_t *tarea_sp = 0;

__attribute__((section(".data"))) 
TCB tcb_tareas[CANT_TAREAS];

uint32_t task_ticks[CANT_TAREAS] = {TICKS_IDLE_TASK, 
                                    TICKS_TAREA_1, 
                                    TICKS_TAREA_2, 
                                    TICKS_TAREA_3};

void(*tareas_fun[CANT_TAREAS])(void) = {tarea_idle, 
                                        tarea_1, 
                                        tarea_2, 
                                        tarea_3};

uint32_t *task_stack_IRQ[CANT_TAREAS] = {&__task_idle_stack_top_irq__, 
                                         &__task_tarea1_stack_top_irq__, 
                                         &__task_tarea2_stack_top_irq__, 
                                         &__task_tarea3_stack_top_irq__};

uint32_t *task_stack_SVC[CANT_TAREAS] = {&__task_idle_stack_top_svc__, 
                                         &__task_tarea1_stack_top_svc__, 
                                         &__task_tarea2_stack_top_svc__, 
                                         &__task_tarea3_stack_top_svc__};

uint32_t *task_stack_SYS[CANT_TAREAS] = {&__task_idle_stack_top_sys__, 
                                         &__task_tarea1_stack_top_sys__, 
                                         &__task_tarea2_stack_top_sys__, 
                                         &__task_tarea3_stack_top_sys__};


void init_irq_stack(void) {
    for (uint32_t i = 0; i < CANT_TAREAS; i++) {
        tcb_tareas[i].sp_irq = task_stack_IRQ[i];

        // Pusheo LR (funcion de la tarea)
        *(--tcb_tareas[i].sp_irq) = (uint32_t) tareas_fun[i];

        // Pusheo R12..R0
        for(uint32_t j = 0; j < 13; j++) {
            *(--tcb_tareas[i].sp_irq) = 0;
        }   

        // Pusheo R0 y SPSR
        uint32_t r0_actual = (uint32_t) tcb_tareas[i].sp_irq;
        *(--tcb_tareas[i].sp_irq) = 0x113; // SPSR para que la tarea corra en modo SVC
        *(--tcb_tareas[i].sp_irq) = r0_actual;
    }
}

void init_svc_stack(void) {
    for (uint32_t i = 0; i < CANT_TAREAS; i++) {
        tcb_tareas[i].sp_svc = task_stack_SVC[i];

        // Pusheo LR (funcion de la tarea)
        *(--tcb_tareas[i].sp_svc) = (uint32_t) tareas_fun[i];

        // Pusheo R12..R0
        for(uint32_t j = 0; j < 13; j++) {
            *(--tcb_tareas[i].sp_svc) = 0;
        }   

        // Pusheo R0 y SPSR
        uint32_t r0_actual = (uint32_t) tcb_tareas[i].sp_svc;
        *(--tcb_tareas[i].sp_svc) = 0x113; // SPSR para que la tarea corra en modo SVC
        *(--tcb_tareas[i].sp_svc) = r0_actual;
    }
}

void init_sys_stack(void) {
    for (uint32_t i = 0; i < CANT_TAREAS; i++) {
        tcb_tareas[i].sp_sys = task_stack_SYS[i];

        // Pusheo LR (funcion de la tarea)
        *(--tcb_tareas[i].sp_sys) = (uint32_t) tareas_fun[i];

        // Pusheo R12..R0
        for(uint32_t j = 0; j < 13; j++) {
            *(--tcb_tareas[i].sp_sys) = 0;
        }   

        // Pusheo R0 y SPSR
        uint32_t r0_actual = (uint32_t) tcb_tareas[i].sp_sys;
        *(--tcb_tareas[i].sp_sys) = 0x11F; // SPSR para que la tarea corra en modo SYS
        *(--tcb_tareas[i].sp_sys) = r0_actual;
    }
}

__attribute__((section(".kernel_text"))) 
void __scheduler_init(void)
{
    // 1. Inicializa los campos básicos de cada TCB (Task Control Block)
    for (uint32_t i = 0; i < CANT_TAREAS; i++) {
        tcb_tareas[i].id = i;
        tcb_tareas[i].ticks = task_ticks[i];
    }
    
    // 2. Llama a las funciones dedicadas para inicializar las pilas de cada modo
    init_irq_stack();
    init_svc_stack();
    init_sys_stack();

}



// Prototipos
#define CANT_TAREAS 4

__attribute__((section(".kernel_text")))
uint32_t *__scheduler(void) {
    // La tarea actual DEBE ser estática para mantener su valor entre llamadas a la función.
    static uint32_t tarea_actual = 0;
    uint32_t tarea_nueva;

    ticks++; 

    // Este bloque solo se ejecuta una vez para configurar la primera tarea.
    if (inicio) {
        inicio = NOT_TAREA_INICIAL;

        // Configura los SP para la primera tarea (tarea 0)
        __asm__ volatile("CPS #0x13"); // Modo SVC
        __asm__ volatile("MOV SP, %0" :: "r"(tcb_tareas[tarea_actual].sp_svc));

        __asm__ volatile("CPS #0x1F"); // Modo SYS
        __asm__ volatile("MOV SP, %0" :: "r"(tcb_tareas[tarea_actual].sp_sys));

        __asm__ volatile("CPS #0x12"); // Volver a modo IRQ
        
        // Retorna el SP_IRQ de la primera tarea para que el handler la inicie.
        return tcb_tareas[tarea_actual].sp_irq;
    }

    // Comprueba si se ha cumplido el tiempo de la tarea actual.
    if (ticks >= tcb_tareas[tarea_actual].ticks) {
        ticks = 0; // Reinicia el contador de ticks.

        // Lógica Round-Robin CORRECTA: La nueva tarea se basa en la actual.
        tarea_nueva = (tarea_actual + 1) % CANT_TAREAS;
        // --- Context Switch ---
        // El SP de la tarea que se detiene (tarea_actual) ya fue guardado por el
        // handler en assembly. No necesitamos guardarlo aquí.
        // Solo necesitamos cargar los SP de la tarea nueva.

        // Cambio a modo SVC para configurar el SP_SVC de la NUEVA tarea.
        __asm__ volatile("CPS #0x13");
        // USA EL ÍNDICE 'tarea_nueva'
        __asm__ volatile("MOV SP, %0" :: "r"(tcb_tareas[tarea_nueva].sp_svc));

        // Cambio a modo SYS para configurar el SP_SYS de la NUEVA tarea.
        __asm__ volatile("CPS #0x1F");
        // USA EL ÍNDICE 'tarea_nueva'
        __asm__ volatile("MOV SP, %0" :: "r"(tcb_tareas[tarea_nueva].sp_sys));

        // Vuelve al modo IRQ para terminar el handler.
        __asm__ volatile("CPS #0x12");

        // Actualiza el índice de la tarea actual para la próxima interrupción.
        tarea_actual = tarea_nueva;
    }

    // Retorna el SP_IRQ de la tarea que debe ejecutarse AHORA.
    // Si no hubo cambio de contexto, será la misma. Si lo hubo, será la nueva.
    return tcb_tareas[tarea_actual].sp_irq;
}

