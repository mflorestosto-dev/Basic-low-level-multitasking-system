#include <stdint.h>
#include "../../inc/uart.h"  // Para usar print_f
#include "../../inc/console_utils.h" // Para Printf
#include "../../inc/kernel_handler_svc.h" // Para la estructura Context

#define SYSCALL_PRINT_STRING 0

extern _uart_t *direccion_uart0;

/**
 * @brief Manejador principal de la excepción SWI/SVC.
 *
 * Esta versión simplificada solo atiende la syscall para imprimir strings.
 *
 * @param sp Puntero al stack de la tarea que generó la excepción.
 */
__attribute__((section(".kernel_text")))
void __kernel_handler_svc(Context* contexto) {
    
    // 1. Extraemos el número de la syscall de la instrucción SWI (SVC)
    // En el caso anterior creo que se hacia de la misma manera pero no estoy seguro, 
    // utilizar una estrutcura aporta mas claridad
    const char *arg0 = (const char *) contexto->gpr[0];
    uint32_t svc_number = contexto->gpr[7];
    switch(svc_number){

        case SYSCALL_PRINT_STRING:
            Printf(arg0);
            break; 

        default:
            Printf("[Kernel] Error: Syscall desconocida numero\n");
            break;
    }
    // 2. Comprobamos si es la syscall para imprimir un string
}