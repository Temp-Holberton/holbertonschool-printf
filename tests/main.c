#include <limits.h>
#include <stdio.h>
#include "../main.h"

/**
 * main - test harness comparing _printf against printf across tasks 0-3
 *
 * Return: Always 0
 */
int main(void)
{
	int r1, r2;
	unsigned int ui;
	void *addr;
	char *null_str;

	null_str = NULL;
	ui = (unsigned int)INT_MAX + 1024;
	addr = (void *)0x7ffe637541f0;
	(void)addr;

	r1 = _printf("Simple sentence.\n");
	r2 = printf("Simple sentence.\n");
	printf("ret: _printf=%d printf=%d\n", r1, r2);

	r1 = _printf("Char:[%c] Str:[%s] Pct:[%%]\n", 'H', "Hello");
	r2 = printf("Char:[%c] Str:[%s] Pct:[%%]\n", 'H', "Hello");
	printf("ret: _printf=%d printf=%d\n", r1, r2);

	r1 = _printf("Null str:[%s]\n", null_str);
	r2 = printf("Null str:[%s]\n", null_str);
	printf("ret: _printf=%d printf=%d\n", r1, r2);

	r1 = _printf("Ints:[%d, %i, %d, %i]\n", 0, -762534, INT_MAX, INT_MIN);
	r2 = printf("Ints:[%d, %i, %d, %i]\n", 0, -762534, INT_MAX, INT_MIN);
	printf("ret: _printf=%d printf=%d\n", r1, r2);

	r1 = _printf("Bin:[%b]\n", 98);
	printf("bin ret: _printf=%d\n", r1);

	r1 = _printf("Unsigned:[%u] Oct:[%o] Hex:[%x, %X]\n", ui, ui, ui, ui);
	r2 = printf("Unsigned:[%u] Oct:[%o] Hex:[%x, %X]\n", ui, ui, ui, ui);
	printf("ret: _printf=%d printf=%d\n", r1, r2);

	return (0);
}
