#ifndef __SVC_HANDLER_H
#define __SVC_HANDLER_H
#include <stdint.h>

typedef struct {
    uint32_t sp;
    uint32_t cpsr;  // Current Program Status Register
    uint32_t gpr[13];    // General-purpose registers
    uint32_t lr;     // Link Register
} Context;

// Prototipo del manejador de SVC
void __kernel_handler_svc(Context* contexto);
#endif /* __SVC_HANDLER_H */