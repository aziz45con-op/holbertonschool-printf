#include "main.h"

/**
 * print_unsigned_dec - prints an unsigned integer in base 10
 * @n: unsigned value to print
 *
 * Return: number of characters printed
 */
static int print_unsigned_dec(unsigned int n)
{
	int count = 0;

	if (n / 10 > 0)
		count += print_unsigned_dec(n / 10);

	count += _putchar((n % 10) + '0');
	return (count);
}

/**
 * print_int - prints a signed decimal integer (%d / %i)
 * @args: variadic argument list pointing to int
 *
 * Return: number of characters printed
 */
int print_int(va_list args)
{
	int val = va_arg(args, int);
	unsigned int mag;
	int count = 0;

	if (val < 0)
	{
		count += _putchar('-');
		mag = (unsigned int)(-(val + 1)) + 1U;
	}
	else
	{
		mag = (unsigned int)val;
	}

	count += print_unsigned_dec(mag);
	return (count);
}
