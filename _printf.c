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
	int written;

	written = 0;

	/* TODO: handle 'c', 's', '%', 'd', 'i', and unknown/invalid specifiers */
	(void)spec;
	(void)args;

	return (written);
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

	i = 0;
	total_printed = 0;

	/* TODO: validate format pointer, initialize va_list, iterate format,
	 * write literal chars and call handle_specifier on '%', clean up va_list,
	 * and return total_printed
	 */
	(void)format;
	va_start(args, format);
	va_end(args);

	return (total_printed);
}
