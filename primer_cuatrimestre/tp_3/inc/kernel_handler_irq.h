#ifndef __IRQ_HANDLER_H
#define __IRQ_HANDLER_H

#include <stdint.h>

typedef struct {
    uint32_t sp;
    uint32_t cpsr;  // Current Program Status Register
    uint32_t gpr[13];    // General-purpose registers
    uint32_t lr;     // Link Register
} Context;

// Prototipo del manejador de IRQ
__attribute__((section(".kernel_text")))
uint32_t* __kernel_handler_irq(Context* contexto);

#endif /* __IRQ_HANDLER_H */
