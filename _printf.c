#include "main.h"

/**
 * handle_specifier - dispatches a conversion specifier to its handler
 * @spec: conversion character after '%'
 * @args: active variadic argument list
 *
 * Return: number of characters written for this specifier
 */
int handle_specifier(char spec, va_list args)
{
	char buf[2];

	if (spec == 'c')
		return (print_char(args));
	if (spec == 's')
		return (print_string(args));
	if (spec == '%')
	{
		buf[0] = '%';
		return ((int)write(1, buf, 1));
	}
	if (spec == 'd' || spec == 'i')
		return (print_int(args));
	if (spec == 'b')
		return (print_binary(args));
	if (spec == 'u')
		return (print_unsigned(args));
	if (spec == 'o')
		return (print_octal(args));
	if (spec == 'x')
		return (print_hex_lower(args));
	if (spec == 'X')
		return (print_hex_upper(args));

	buf[0] = '%';
	buf[1] = spec;
	return ((int)write(1, buf, 2));
}

/**
 * _printf - produces output according to a format string
 * @format: format string containing directives and literal characters
 *
 * Return: total number of characters printed, or -1 on error
 */
int _printf(const char *format, ...)
{
	va_list args;
	int i;
	int total_printed;

	if (format == NULL)
		return (-1);

	i = 0;
	total_printed = 0;
	va_start(args, format);

	while (format[i] != '\0')
	{
		if (format[i] == '%')
		{
			if (format[i + 1] == '\0')
			{
				va_end(args);
				return (-1);
			}
			total_printed += handle_specifier(format[i + 1], args);
			i += 2;
		}
		else
		{
			total_printed += (int)write(1, &format[i], 1);
			i++;
		}
	}

	va_end(args);
	return (total_printed);
}
