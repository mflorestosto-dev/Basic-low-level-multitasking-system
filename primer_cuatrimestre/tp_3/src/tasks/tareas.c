#include "stdint.h"
#include "../../inc/tareas.h"
#include "../../inc/console_utils.h" // Para my_strcpy, my_strcat, my_itoa

#define VALOR_INICIAL_TAREA_3 84
#define VALOR_INICIAL_TAREA_2 28
#define TERMINOS_FIBONACCI 15
#define SYSCALL_PRINT_STRING 0
#define SYSCALL_PRINT_UINT 1

// Prototipos de las funciones que necesitamos
extern uint32_t udiv(uint32_t dividendo, uint32_t divisor);
extern uint32_t umod(uint32_t dividendo, uint32_t divisor);
extern char* my_itoa(int num, char* str, int base);
extern char* my_strcat(char* dest, const char* src);
extern char* my_strcpy(char* dest, const char* src);
extern void sys_print(const char *buf);

__attribute__((section(".idle_text"))) void tarea_idle(void){
    while(1){
        char buffer[64];
        my_strcpy(buffer, "Tarea idle en espera...\n");
        
        register uint32_t r0 __asm__("r0") = (uint32_t) buffer;
        register uint32_t r7 __asm__("r7") = SYSCALL_PRINT_STRING;
        
        __asm__ volatile ("SVC #0"::"r" (r0), "r" (r7): "memory");
        // Pequeño retardo
        __asm__("WFI"); // Wait For Interrupt
    }
}

/**
 * @brief Tarea 1: Sucesión de Fibonacci continua.
 */
__attribute__((section(".tarea1_text"))) void tarea_1(void){
    while(1){
        // Búferes locales para esta tarea
        char buffer[256];
        char temp_num[12];
        uint32_t a = 0, b = 1, next;

        // 1. Construir el string completo
        my_strcpy(buffer, "Tarea 1: Fibonacci\n");
        for(uint32_t i = 0; i < TERMINOS_FIBONACCI; i++) {
            my_strcat(buffer, "  -> ");
            my_itoa(a, temp_num, 10);
            my_strcat(buffer, temp_num);
            my_strcat(buffer, "\n");

            next = a + b;
            a = b;
            b = next;
        }
        // 2. Imprimir el string de una sola vez
        register uint32_t r0 __asm__("r0") = (uint32_t) buffer;
        register uint32_t r7 __asm__("r7") = SYSCALL_PRINT_STRING;
        
        __asm__ volatile ("SVC #0"::"r" (r0), "r" (r7): "memory");
    }
}   
    
/**
 * @brief Tarea 2: Conjetura de Collatz continua.
 */
__attribute__((section(".tarea2_text"))) void tarea_2(void){
    while(1){
        // Búferes locales para esta tarea
        char buffer[512]; // Collatz puede generar secuencias largas
        char temp_num[12];
        uint32_t n = VALOR_INICIAL_TAREA_2;

        // 1. Construir el string completo
        my_strcpy(buffer, "Tarea 2: Collatz\n  -> Inicio: ");
        my_itoa(n, temp_num, 10);
        my_strcat(buffer, temp_num);
        my_strcat(buffer, "\n");

        while (n != 1) {
            if (n & 1) { // Si es impar
                n = 3 * n + 1;
            } else { // Si es par
                n = udiv(n, 2);
            }
            my_strcat(buffer, "  -> ");
            my_itoa(n, temp_num, 10);
            my_strcat(buffer, temp_num);
            my_strcat(buffer, "\n");
        }
        // 2. Imprimir el string de una sola vez
        register uint32_t r0 __asm__("r0") = (uint32_t) buffer;
        register uint32_t r7 __asm__("r7") = SYSCALL_PRINT_STRING;
        
        __asm__ volatile ("SVC #0"::"r" (r0), "r" (r7): "memory");

        // 3. Pequeño retardo
    }
}

/**
 * @brief Tarea 3: Factorización en números primos continua.
 */
__attribute__((section(".tarea3_text"))) void tarea_3(void){
    while(1){
        // Búferes locales para esta tarea
        char buffer[256];
        char temp_num[12];
        uint32_t n = VALOR_INICIAL_TAREA_3;
        uint32_t divisor = 2;
        
        // 1. Construir el string completo
        my_strcpy(buffer, "Tarea 3: Factores primos de ");
        my_itoa(n, temp_num, 10);
        my_strcat(buffer, temp_num);
        my_strcat(buffer, "\n  -> Factores: ");

        uint32_t temp_n = n;
        while (temp_n > 1) {
            if (umod(temp_n, divisor) == 0) {
                my_itoa(divisor, temp_num, 10);
                my_strcat(buffer, temp_num);
                my_strcat(buffer, " ");
                temp_n = udiv(temp_n, divisor);
            } else {
                divisor++;
            }
        }        
        // 2. Imprimir el string de una sola vez
        register uint32_t r0 __asm__("r0") = (uint32_t) buffer;
        register uint32_t r7 __asm__("r7") = SYSCALL_PRINT_STRING;
        
        __asm__ volatile ("SVC #0"::"r" (r0), "r" (r7): "memory");        
    }
}