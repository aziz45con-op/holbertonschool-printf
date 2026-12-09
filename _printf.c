#include <stddef.h>
#include "main.h"

/**
 * handle_spec - handles format specifiers after '%'
 * @spec: specifier character
 * @args: variadic argument list
 *
 * Return: number of characters printed, or -1 on error
 */
static int handle_spec(char spec, va_list args)
{
	if (spec == 'd' || spec == 'i')
		return (print_int(args));

	return (-1);
}

/**
 * _printf - produces output according to a format string
 * @format: format string
 *
 * Return: number of characters printed (excluding null byte), or -1 on error
 */
int _printf(const char *format, ...)
{
	va_list args;
	int total = 0;
	int added;
	size_t i = 0;

	if (!format)
		return (-1);

	va_start(args, format);
	while (format[i] != '\0')
	{
		if (format[i] == '%')
		{
			i++;
			if (format[i] == '\0')
			{
				va_end(args);
				return (-1);
			}
			added = handle_spec(format[i], args);
			if (added < 0)
			{
				va_end(args);
				return (-1);
			}
			total += added;
		}
		else
		{
			added = _putchar(format[i]);
			if (added < 0)
			{
				va_end(args);
				return (-1);
			}
			total += added;
		}
		i++;
	}
	va_end(args);
	return (total);
}
