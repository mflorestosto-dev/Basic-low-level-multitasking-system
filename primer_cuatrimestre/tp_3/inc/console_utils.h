/**
 * Archivo: console_utils.h
 * Función: archivo de definiciones para el uso de la función Printf() para enviar strings por UART.
 * Autor: Luciano Ferreyro
 **/

#ifndef __CONSOLE_UTILS_H
#define __CONSOLE_UTILS_H

extern void Printf(const char *string,...);
char* my_itoa(int num, char* str, int base);
char* my_strcpy(char* dest, const char* src);
char* my_strcat(char* dest, const char* src);
uint32_t udiv(uint32_t dividendo, uint32_t divisor);
uint32_t umod(uint32_t dividendo, uint32_t divisor);

#endif //__CONSOLE_UTILS_H

