#include "main.h"

/**
 * print_char - writes a single char argument to stdout
 * @args: variadic argument list containing the char as an int
 *
 * Return: number of characters written (1 on success)
 */
int print_char(va_list args)
{
	char c;

	c = 0;

	/* TODO: extract char from args via va_arg(args, int) and write to stdout */
	(void)args;
	(void)c;

	return (0);
}

/**
 * print_string - writes a string argument to stdout
 * @args: variadic argument list containing a char * string
 *
 * Return: number of characters written
 */
int print_string(va_list args)
{
	char *str;
	int len;

	str = NULL;
	len = 0;

	/* TODO: extract string from args, handle NULL string safely,
	 * compute length, write to stdout, and return byte count
	 */
	(void)args;
	(void)str;

	return (len);
}
