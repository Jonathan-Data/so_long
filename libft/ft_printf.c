/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jolauwer <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/28 13:58:27 by jolauwer          #+#    #+#             */
/*   Updated: 2025/09/01 14:55:20 by jolauwer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "ft_printf.h"

int	ft_putchar_len(char c)
{
	return (write(1, &c, 1));
}

int	ft_putstr_len(char *str)
{
	int	len;

	len = 0;
	if (!str)
		return (ft_putstr_len("(null)"));
	while (*str)
		len += ft_putchar_len(*str++);
	return (len);
}

int	ft_putnumb_len(int n)
{
	int	len;

	len = 0;
	if (n == -2147483648)
		return (ft_putstr_len("-2147483648"));
	if (n < 0)
	{
		len += ft_putchar_len('-');
		n = -n;
	}
	if (n >= 10)
		len += ft_putnumb_len(n / 10);
	len += ft_putchar_len((n % 10) + '0');
	return (len);
}

int	ft_convert(va_list args, const char type)
{
	if (type == 'c')
		return (ft_putchar_len(va_arg(args, int)));
	else if (type == 's')
		return (ft_putstr_len(va_arg(args, char *)));
	else if (type == 'p')
		return (ft_pointer(va_arg(args, unsigned long long)));
	else if (type == 'd' || type == 'i')
		return (ft_putnumb_len(va_arg(args, int)));
	else if (type == 'u')
		return (ft_unsigned(va_arg(args, unsigned int)));
	else if (type == 'x' || type == 'X')
		return (ft_hex(va_arg(args, unsigned int), type));
	else if (type == '%')
		return (ft_putchar_len('%'));
	return (0);
}

int	ft_printf(const char *format, ...)
{
	va_list	args;
	int		len;
	int		i;

	len = 0;
	i = 0;
	va_start(args, format);
	while (format[i])
	{
		if (format[i] == '%')
		{
			i++;
			if (format[i])
				len += ft_convert(args, format[i]);
			else
				break ;
		}
		else
			len += ft_putchar_len(format[i]);
		i++;
	}
	va_end(args);
	return (len);
}
