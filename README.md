# printf

Custom implementation of the C standard library `printf` function (`_printf`) written in C89/GNU89.

## Description
`_printf` writes formatted output to `stdout` (`fd = 1`) according to a `format` string and returns the total number of characters printed (excluding the null byte), or `-1` on error.

## Supported Conversion Specifiers (Task 0)
- `%c`: Prints a single character (including `'\0'`).
- `%s`: Prints a string (prints `(null)` if the string pointer is `NULL`).
- `%%`: Prints a literal `%` character.

## Compilation
Compiled with strict flags:
```bash
gcc -std=gnu89 -Wall -Wextra -Werror -pedantic *.c -o printf_test
cat << 'EOF' > _printf.c
#include "main.h"

/**
 * write_char - writes a single character to stdout
 * @c: character to write
 *
 * Return: 1 on success, -1 on error
 */
static int write_char(char c)
{
	if (write(1, &c, 1) != 1)
		return (-1);
	return (1);
}

/**
 * write_str - writes a string to stdout
 * @str: string to write (handles NULL as "(null)")
 *
 * Return: number of bytes written, or -1 on error
 */
static int write_str(const char *str)
{
	int len = 0;

	if (!str)
		str = "(null)";

	while (str[len])
		len++;

	if (len > 0 && write(1, str, (size_t)len) != (ssize_t)len)
		return (-1);

	return (len);
}

/**
 * handle_spec - handles a conversion specifier after '%'
 * @spec: specifier character
 * @args: variadic argument list
 *
 * Return: number of characters written, or -1 on error
 */
static int handle_spec(char spec, va_list args)
{
	int written = 0;
	int extra;

	if (spec == 'c')
		return (write_char((char)va_arg(args, int)));
	if (spec == 's')
		return (write_str(va_arg(args, const char *)));
	if (spec == '%')
		return (write_char('%'));

	written = write_char('%');
	if (written == -1)
		return (-1);

	extra = write_char(spec);
	if (extra == -1)
		return (-1);

	return (written + extra);
}

/**
 * _printf - produces output according to a format string
 * @format: character string containing zero or more directives
 *
 * Return: number of characters printed, or -1 on error
 */
int _printf(const char *format, ...)
{
	va_list args;
	int count = 0;
	int written;

	if (!format)
		return (-1);

	va_start(args, format);

	while (*format)
	{
		if (*format != '%')
		{
			written = write_char(*format);
		}
		else
		{
			format++;
			if (*format == '\0')
			{
				va_end(args);
				return (-1);
			}
			written = handle_spec(*format, args);
		}

		if (written == -1)
		{
			va_end(args);
			return (-1);
		}

		count += written;
		format++;
	}

	va_end(args);
	return (count);
}
