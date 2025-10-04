#include "stdint.h"
#include "../../inc/scheduler.h"
#include "../../inc/tareas.h"

extern const uint32_t   __task_idle_stack_top_irq__, 
                        __task_tarea1_stack_top_irq__,
                        __task_tarea2_stack_top_irq__, 
                        __task_tarea3_stack_top_irq__;

extern const uint32_t   __task_idle_stack_top_svc__,
                        __task_tarea1_stack_top_svc__,
                        __task_tarea2_stack_top_svc__,
                        __task_tarea3_stack_top_svc__;

extern uint32_t         __task_idle_stack_top_sys__,
                        __task_tarea1_stack_top_sys__,
                        __task_tarea2_stack_top_sys__,
                        __task_tarea3_stack_top_sys__;

extern void tarea_idle(void);
extern void tarea_1(void);
extern void tarea_2(void); 
extern void tarea_3(void);

__attribute__((section(".data"))) uint32_t ticks = 0;
__attribute__((section(".data"))) uint32_t tarea_actual = 0;
__attribute__((section(".data"))) uint32_t *tarea_sp = 0;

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

uint32_t *task_stack_IRQ[CANT_TAREAS] = {(uint32_t*)&__task_idle_stack_top_irq__, 
                                         (uint32_t*)&__task_tarea1_stack_top_irq__, 
                                         (uint32_t*)&__task_tarea2_stack_top_irq__, 
                                         (uint32_t*)&__task_tarea3_stack_top_irq__};

uint32_t *task_stack_SVC[CANT_TAREAS] = {(uint32_t*)&__task_idle_stack_top_svc__, 
                                         (uint32_t*)&__task_tarea1_stack_top_svc__, 
                                         (uint32_t*)&__task_tarea2_stack_top_svc__, 
                                         (uint32_t*)&__task_tarea3_stack_top_svc__};

uint32_t *task_stack_SYS[CANT_TAREAS] = {(uint32_t*)&__task_idle_stack_top_sys__, 
                                         (uint32_t*)&__task_tarea1_stack_top_sys__, 
                                         (uint32_t*)&__task_tarea2_stack_top_sys__, 
                                         (uint32_t*)&__task_tarea3_stack_top_sys__};

//En el caso anterior incializaba cada stack de la misma manera y no estaba bien, ya que tampoco estaba 
//inicializando el spsr ni el contexto como se debia y ademas estaba pisando el stack de sistema con el de svc y el de sys, estaba mezclando todo

//En este caso estoy incializando cada stack de manera diferente, ya que cada tarea tiene su propia funcion
//y su propio stack de sistema, por lo que cada una debe tener su propio contexto y spsr

__attribute__((section(".kernel_text"))) 
void __scheduler_init(void)
{
    // 1. Inicializa los campos básicos de cada TCB (Task Control Block)
    for (uint32_t i = 0; i < CANT_TAREAS; i++) {
        tcb_tareas[i].id = i;
        tcb_tareas[i].ticks = task_ticks[i];
        tcb_tareas[i].sp_irq = task_stack_IRQ[i];
        tcb_tareas[i].sp_svc = task_stack_SVC[i];
        tcb_tareas[i].sp_sys = task_stack_SYS[i];

        // Pusheo LR (funcion de la tarea)
        tcb_tareas[i].task_func = tareas_fun[i];
        tcb_tareas[i].sp_irq--;
        *(tcb_tareas[i].sp_irq) = (uint32_t) tareas_fun[i];
        tcb_tareas[i].lr_sys = (uint32_t*) tareas_fun[i];

        // Pusheo R12..R0
        for(uint32_t j = 0; j < 13; j++) {
            tcb_tareas[i].sp_irq--;
            *(tcb_tareas[i].sp_irq) = 0;
        }   

        // Pusheo R0 y SPSR
        uint32_t r0_actual = (uint32_t) tcb_tareas[i].sp_irq;

        // Inicialización del SPSR
        // Modo SYS, IRQ deshabilitadas, FIQ deshabilitadas, Abort deshabilitadas
        // Aca es donde tambien ya dejo incializado el spsr para que la tarea y todo arranque y corra en modo sys
        uint32_t cpsr_inicial = 0;
        cpsr_inicial |= CPSR_MODE_SYS; // Modo SYS
        cpsr_inicial |= CPSR_A_MASK; // Mask Abort

        tcb_tareas[i].sp_irq--;
        *(tcb_tareas[i].sp_irq) = cpsr_inicial; // SPSR para que la tarea corra en modo SYS

        tcb_tareas[i].sp_irq--;
        *(tcb_tareas[i].sp_irq) = r0_actual; // R0

    }                      
        
    asm volatile("CPS %0"::"i"(CPSR_MODE_IRQ):"memory"); // Cambio a modo IRQ    
    asm volatile("MOV SP, %0"::"r"(tcb_tareas[0].sp_irq):"memory"); // Inicializo el SP_IRQ

    asm volatile("CPS %0"::"i"(CPSR_MODE_SVC):"memory"); // Cambio a modo SVC
    asm volatile("MOV SP, %0"::"r"(tcb_tareas[0].sp_svc):"memory"); // Inicializo el SP_SVC

    asm volatile("CPS %0"::"i"(CPSR_MODE_SYS):"memory"); // Cambio a modo SYS
    asm volatile("MOV SP, %0"::"r"(tcb_tareas[0].sp_sys):"memory"); // Inicializo el SP_SYS
}

__attribute__((section(".kernel_text")))
uint32_t *__scheduler(void) {
    // La tarea actual DEBE ser estática para mantener su valor entre llamadas a la función.
    ticks++; 

    //  ESTE BLOQUE YA NO ES NECESARIO YA QUE SE CONFIGURO TODO EN EL SCHEDULER_INIT,
    //  LO QUE YO ESTABA HACIENDO MAL TAMBIEN ES QUE ESTABA INCIALIZANDO DOS VECES EL SP_SYS
    
    // Este bloque solo se ejecuta una vez para configurar la primera tarea.
    /*if (inicio) {
        inicio = NOT_TAREA_INICIAL;

        // Configura los SP para la primera tarea (tarea 0)
        asm volatile("CPS #0x13"); // Modo SVC
        asm volatile("MOV SP, %0" :: "r"(tcb_tareas[tarea_actual].sp_svc));

        asm volatile("CPS #0x1F"); // Modo SYS
        asm volatile("MOV SP, %0" :: "r"(tcb_tareas[tarea_actual].sp_sys));

        asm volatile("CPS #0x12"); // Volver a modo IRQ
        
        // Retorna el SP_IRQ de la primera tarea para que el handler la inicie.
        return tcb_tareas[tarea_actual].sp_irq;
    }*/

    // Comprueba si se ha cumplido el tiempo de la tarea actual.
    if (ticks >= tcb_tareas[tarea_actual].ticks) {
        ticks = 0; // Reinicia el contador de ticks.
        tcb_tareas[tarea_actual].sp_irq = tarea_sp; // Actualiza el SP_IRQ de la tarea actual.

        // Lógica Round-Robin CORRECTA: La nueva tarea se basa en la actual.
        // --- Context Switch ---
        // El SP de la tarea que se detiene (tarea_actual) ya fue guardado por el
        // handler en assembly. No necesitamos guardarlo aquí.
        // Solo necesitamos cargar los SP de la tarea nueva.

        // Cambio a modo SYS para primero guardar el contexto de SYS de la tarea actual
        // y luego cargar el contexto de SYS de la nueva tarea.
        asm volatile("CPS %0"::"i"(CPSR_MODE_SYS):"memory"); // Cambio a modo SYS 
        asm volatile("MOV %0, SP"::"r"(tcb_tareas[tarea_actual].sp_sys):"memory"); // GUARDA EL SP_SYS DE LA TAREA ACTUAL
        asm volatile("MOV SP, %0":: "r"(tcb_tareas[(tarea_actual + 1) % CANT_TAREAS].sp_sys): "memory"); // CARGA EL SP_SYS DE LA NUEVA TAREA

        // Ahora ademas tenemos que guardar lr de modo sys para saber que 
        // funcion es la que tiene que ejecutar la tarea siguiente
        asm volatile("MOV %0, LR" :: "r"(tcb_tareas[tarea_actual].lr_sys) : "memory"); // GUARDA EL LR_SYS DE LA TAREA ACTUAL
        asm volatile("MOV LR, %0" :: "r"(tcb_tareas[(tarea_actual + 1) % CANT_TAREAS].lr_sys): "memory"); // CARGA EL LR_SYS DE LA NUEVA TAREA

        // Cambio a modo SVC para guardar el SP_SVC de la carga actual y 
        // cargar el SP_SVC de la nueva tarea.
        asm volatile("CPS %0"::"i"(CPSR_MODE_SVC):"memory"); // Cambio a modo SVC
        asm volatile("MOV %0, SP"::"r"(tcb_tareas[tarea_actual].sp_svc):"memory"); // GUARDA EL SP_SVC DE LA TAREA ACTUAL
        asm volatile("MOV SP, %0":: "r"(tcb_tareas[(tarea_actual + 1) % CANT_TAREAS].sp_svc): "memory"); // CARGA EL SP_SVC DE LA NUEVA TAREA

        // Finalmente, cambio a modo IRQ para cargar el SP_IRQ de la nueva tarea.
        asm volatile("CPS %0"::"i"(CPSR_MODE_IRQ):"memory");

        tarea_actual = (tarea_actual + 1) % CANT_TAREAS; // Actualiza la tarea nueva.
    }

    // Retorna el SP_IRQ de la tarea que debe ejecutarse AHORA.
    // Si no hubo cambio de contexto, será la misma. Si lo hubo, será la nueva.
    return tcb_tareas[tarea_actual].sp_irq;
}

