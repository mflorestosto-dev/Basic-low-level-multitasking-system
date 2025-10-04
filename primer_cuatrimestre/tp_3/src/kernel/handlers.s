/*
Este archivo define los manejadores de excepciones (handlers). 
Cada sección (b .) significa que cuando ocurre esa excepción, el procesador 
se queda en un bucle infinito (esperando que el usuario lo depure).
 */


.global	_reset_vector
.global handler_UND
.global handler_SVC
.global handler_prefetch_abort
.global handler_data_abort
.global handler_reserved
.global handler_IRQ
.global handler_FIQ


.extern kernel_handler_irq
.extern kernel_handler_svc

.section .handlers

.align 4
handler_UND:       
    b .

.align 4
handler_SVC:         
    //Entra la excepcion, se guardan Link register,los registros del momento en donde se esta, el SP y el SPSR
    STMFD  sp!, {R0-R12, LR}   
    MRS R8, SPSR
    MOV R7, SP
    PUSH {R7, R8}
    //Guardado completo, lo que estaba haceidno mal es que solo pusheaba los registros de R0 a R12 y el LR, pero no el SP y SPSR    

    MOV R0, SP
    BL __kernel_handler_svc
    
    POP     {R7, R8}                // Devuelvo de la pila los registros que tienen el SPSR y el SP
    MOV     SP, R7                  // Cargo al SP con el valor que tenia antes de pushear
    MSR     SPSR, R8                // Cargo al SPSR con el valor guardado que tenian en la pila (ahora en R8) 
    LDMFD   SP!, {R0-R12, LR}       // Actualizo el CPSR con el SPSR
    MOVS    PC, LR                  // Vuelvo a la instruccion que estaba ejecutando antes de la excepcion
    //Aca lo mismo, se reconstruye la pila y se vuelve a la ejecucion normal, 
    //lo que estaba haciendo mal es que no restauraba el SP y SPSR

.align 4
handler_prefetch_abort:      
    b .

.align 4
handler_data_abort:          
    b .

.align 4
handler_reserved:    
    b .

.align 4
handler_IRQ:         

    //Entra la excepcion, se guardan Link register,los registros del momento en donde se esta, el SP y el SPSR
    SUB LR, LR, #4  //restamos 4 al lr debido a que cunado iterrupimos una instruccion en el lr ya se guardo la instruccion siguiente 
                    //y dejariamos incompleta la que etsaba
    STMFD  sp!, { R0-R12, LR }   
    MRS R8, SPSR
    MOV R7, SP
    PUSH {R7, R8}
    //Guardado completo

    // Manejo de excepcion
    MOV R0, SP
    BL __kernel_handler_irq

    //Se vuelve todo como estaba antes, se recontruye la pila
    MOV SP,R0
    POP {R7,R8}
    MOV SP, R7
    MSR SPSR, R8
    LDMFD sp!, {R0-R12, PC}^

.align 4
handler_FIQ:         
    b .

.end
