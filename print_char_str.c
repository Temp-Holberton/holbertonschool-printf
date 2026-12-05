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

	c = (char)va_arg(args, int);
	return ((int)write(1, &c, 1));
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

	str = va_arg(args, char *);
	if (str == NULL)
		str = "(null)";

	len = 0;
	while (str[len] != '\0')
		len++;

	return ((int)write(1, str, (size_t)len));
}
