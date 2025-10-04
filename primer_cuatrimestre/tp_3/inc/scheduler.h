#include <stdint.h>

typedef struct {
    void (*task_func)(void); // Puntero a la función de la tarea
    uint32_t* sp_svc;
    uint32_t* sp_irq; 
    uint32_t* sp_sys;       // Stack pointer de la tarea
    uint32_t* lr_sys;       // Link register de la tarea (modo SYS)
    uint32_t  ticks;         // Ticks asignados a esta tarea
    uint32_t  id;            // Cuántos ticks van ejecutados
} TCB;



// Prototipos del scheduler
uint32_t *__scheduler(void);
void __scheduler_init(void);

// Estado de la tarea para el scheduler
#define TAREA_INICIAL 1
#define NOT_TAREA_INICIAL 0

// Definiciones para el scheduler
#define CANT_TAREAS 4
#define TIEMPO_EJECUCION_TOTAL 30

// Ticks de cada tarea
#define TICKS_TAREA_1 8
#define TICKS_TAREA_2 12
#define TICKS_TAREA_3 5
#define TICKS_IDLE_TASK  (TIEMPO_EJECUCION_TOTAL - (TICKS_TAREA_1 + TICKS_TAREA_2 + TICKS_TAREA_3))


// Definición de máscaras y valores para CPSR
#define CPSR_MODE_USER   0x10        // modo User   (10000b)
#define CPSR_MODE_FIQ    0x11        // modo FIQ    (10001b)
#define CPSR_MODE_IRQ    0x12        // modo IRQ    (10010b)
#define CPSR_MODE_SVC    0x13        // modo SVC    (10011b)
#define CPSR_MODE_ABT    0x17        // modo ABT    (10111b)
#define CPSR_MODE_UND    0x1B        // modo UND    (11011b)
#define CPSR_MODE_SYS    0x1F        // modo System (11111b)

#define CPSR_T_MASK      (1 << 5)      // bit Thumb/ARM  (1=Thumb, 0=ARM)
#define CPSR_F_MASK      (1 << 6)      // mask FIQ       (1=deshabilitado)
#define CPSR_I_MASK      (1 << 7)      // mask IRQ       (1=deshabilitado)
#define CPSR_A_MASK      (1 << 8)      // mask Abort     (1=deshabilitado)
