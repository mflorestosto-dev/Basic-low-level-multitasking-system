#include "../../inc/gic.h"    // El header de gic.c 
#include "../../inc/timer.h"  // El header de timer.c
#include "../../inc/scheduler.h"   // El header de scheduler.c
#include "../../inc/uart.h"  // El header de uart.c

void board_init(void);
_uart_t *direccion_uart0;

__attribute__((section(".start"))) void board_init()
{
    
    //Inicializacion de gic y timer
    __gic_init();
    __timer_init();
    __scheduler_init();
    direccion_uart0 = __uart_init(0);
}