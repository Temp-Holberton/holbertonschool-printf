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

#endif /* MAIN_H */
