#include <stdarg.h>
#include <unistd.h>

/**
 * write_char - writes a single character to stdout
 * @c: character to write
 *
 * Return: 1 on success, -1 on error
 */
static int write_char(char c)
{
	return (write(1, &c, 1) == 1 ? 1 : -1);
}

/**
 * write_str - writes a string to stdout
 * @str: string to write (handles NULL as "(null)")
 *
 * Return: number of bytes written, or -1 on error
 */
static int write_str(const char *str)
{
	int count = 0;

	if (!str)
		str = "(null)";

	while (*str)
	{
		if (write_char(*str) == -1)
			return (-1);
		count++;
		str++;
	}

	return (count);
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
			if (written == -1)
			{
				va_end(args);
				return (-1);
			}
			count += written;
		}
		else
		{
			format++;
			if (*format == '\0')
			{
				va_end(args);
				return (-1);
			}

			switch (*format)
			{
				case 'c':
					written = write_char((char)va_arg(args, int));
					break;
				case 's':
					written = write_str(va_arg(args, const char *));
					break;
				case '%':
					written = write_char('%');
					break;
				default:
					written = write_char('%');
					if (written != -1)
					{
						int next_written = write_char(*format);

						if (next_written == -1)
							written = -1;
						else
							written += next_written;
					}
					break;
			}

			if (written == -1)
			{
				va_end(args);
				return (-1);
			}
			count += written;
		}
		format++;
	}

	va_end(args);
	return (count);
}
