#include <stdint.h>

typedef struct {
    uint32_t* sp_svc;
    uint32_t* sp_irq;        // Stack pointer de la tarea
    uint32_t* sp_sys;
    uint32_t  ticks;         // Ticks asignados a esta tarea
    uint32_t  id;            // Cuántos ticks van ejecutados
} TCB;

typedef struct {
    uint32_t r0;
    uint32_t r1;
    uint32_t r2;
    uint32_t r3;
    uint32_t r4;
    uint32_t r5;
    uint32_t r6;
    uint32_t r7;
    uint32_t r8;
    uint32_t r9;
    uint32_t r10;
    uint32_t r11;
    uint32_t r12;
    uint32_t lr;
    uint32_t pc;
    uint32_t spsr;
} context_t;

void init_svc_stack(void);
void init_irq_stack(void);
void init_sys_stack(void);
uint32_t *__scheduler(void);
void __scheduler_init(void);
