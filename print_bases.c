#include "main.h"

/**
 * print_base_digits - writes an unsigned int in base 8, 10, or 16
 * @num: unsigned integer value to format
 * @base: target numeric base (8, 10, or 16)
 * @uppercase: non-zero for uppercase hex digits ('A'-'F'), 0 for lowercase
 *
 * Return: number of characters written
 */
int print_base_digits(unsigned int num, unsigned int base, int uppercase)
{
	int count;
	char ch;
	const char *digits;

	count = 0;
	digits = uppercase ? "0123456789ABCDEF" : "0123456789abcdef";

	if (num / base > 0u)
		count += print_base_digits(num / base, base, uppercase);

	ch = digits[num % base];
	count += (int)write(1, &ch, 1);
	return (count);
}

/**
 * print_unsigned - writes an unsigned decimal integer (%u)
 * @args: variadic argument list containing an unsigned int
 *
 * Return: number of characters written
 */
int print_unsigned(va_list args)
{
	unsigned int num;

	num = va_arg(args, unsigned int);
	return (print_base_digits(num, 10u, 0));
}

/**
 * print_octal - writes an unsigned octal integer (%o)
 * @args: variadic argument list containing an unsigned int
 *
 * Return: number of characters written
 */
int print_octal(va_list args)
{
	unsigned int num;

	num = va_arg(args, unsigned int);
	return (print_base_digits(num, 8u, 0));
}

/**
 * print_hex_lower - writes a lowercase hexadecimal unsigned integer (%x)
 * @args: variadic argument list containing an unsigned int
 *
 * Return: number of characters written
 */
int print_hex_lower(va_list args)
{
	unsigned int num;

	num = va_arg(args, unsigned int);
	return (print_base_digits(num, 16u, 0));
}

/**
 * print_hex_upper - writes an uppercase hexadecimal unsigned integer (%X)
 * @args: variadic argument list containing an unsigned int
 *
 * Return: number of characters written
 */
int print_hex_upper(va_list args)
{
	unsigned int num;

	num = va_arg(args, unsigned int);
	return (print_base_digits(num, 16u, 1));
}
