#include "main.h"

/**
 * print_binary_digits - writes unsigned int bits in base 2
 * @num: unsigned integer value to convert to binary
 *
 * Return: number of binary digits written
 */
int print_binary_digits(unsigned int num)
{
	int count;
	char bit;

	count = 0;
	if (num / 2u > 0u)
		count += print_binary_digits(num / 2u);

	bit = (char)((num % 2u) + '0');
	count += (int)write(1, &bit, 1);
	return (count);
}

/**
 * print_binary - converts an unsigned int argument to binary (%b)
 * @args: variadic argument list containing an unsigned int
 *
 * Return: number of characters written
 */
int print_binary(va_list args)
{
	unsigned int num;

	num = va_arg(args, unsigned int);
	return (print_binary_digits(num));
}
