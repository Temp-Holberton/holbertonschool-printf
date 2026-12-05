#include "main.h"

/**
 * print_unsigned_digits - recursively writes base-10 digits
 * @num: non-negative magnitude to print in decimal
 *
 * Return: number of digit characters written
 */
int print_unsigned_digits(unsigned int num)
{
	int count;
	char digit;

	count = 0;
	if (num / 10u > 0u)
		count += print_unsigned_digits(num / 10u);

	digit = (char)((num % 10u) + '0');
	count += (int)write(1, &digit, 1);
	return (count);
}

/**
 * print_int - writes a signed decimal integer (%d / %i) to stdout
 * @args: variadic argument list containing an int
 *
 * Return: number of characters written
 */
int print_int(va_list args)
{
	int n;
	unsigned int mag;
	int count;
	char minus;

	n = va_arg(args, int);
	count = 0;

	if (n < 0)
	{
		minus = '-';
		count += (int)write(1, &minus, 1);
		mag = (unsigned int)(-(n + 1)) + 1u;
	}
	else
	{
		mag = (unsigned int)n;
	}

	count += print_unsigned_digits(mag);
	return (count);
}
