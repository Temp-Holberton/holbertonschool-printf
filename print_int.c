#include "main.h"

/**
 * print_unsigned_digits - recursively or iteratively writes base-10 digits
 * @num: non-negative magnitude to print in decimal
 *
 * Return: number of digit characters written
 */
int print_unsigned_digits(unsigned int num)
{
	int count;

	count = 0;

	/* TODO: print digits of num in base 10 using write and return count */
	(void)num;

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

	n = 0;
	mag = 0;
	count = 0;

	/* TODO: extract int from args, handle negative values (including INT_MIN)
	 * safely via unsigned int magnitude, write '-' if negative, call
	 * print_unsigned_digits(mag), and return total count
	 */
	(void)args;
	(void)n;
	(void)mag;

	return (count);
}
