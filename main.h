#ifndef MAIN_H
#define MAIN_H

#include <stdarg.h>
#include <unistd.h>

int _printf(const char *format, ...);
int handle_specifier(char spec, va_list args);
int print_char(va_list args);
int print_string(va_list args);
int print_int(va_list args);
int print_unsigned_digits(unsigned int num);
int print_binary(va_list args);
int print_binary_digits(unsigned int num);
int print_unsigned(va_list args);
int print_octal(va_list args);
int print_hex_lower(va_list args);
int print_hex_upper(va_list args);
int print_base_digits(unsigned int num, unsigned int base, int uppercase);

#endif /* MAIN_H */
