/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_hexadecimal.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jolauwer <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/28 14:14:03 by jolauwer          #+#    #+#             */
/*   Updated: 2025/04/28 14:49:49 by jolauwer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "ft_printf.h"

int	ft_hexlen(unsigned int num)
{
	int	len;

	len = 0;
	if (num == 0)
		return (1);
	while (num != 0)
	{
		num = num / 16;
		len++;
	}
	return (len);
}

void	ft_puthex(unsigned int num, const char type)
{
	if (num >= 16)
	{
		ft_puthex(num / 16, type);
		ft_puthex(num % 16, type);
	}
	else
	{
		if (num <= 9)
			ft_putchar_len((num + '0'));
		else
		{
			if (type == 'x')
				ft_putchar_len((num - 10 + 'a'));
			if (type == 'X')
				ft_putchar_len((num - 10 + 'A'));
		}
	}
}

int	ft_hex(unsigned int num, const char type)
{
	if (num == 0)
		return (write(1, "0", 1));
	else
		ft_puthex(num, type);
	return (ft_hexlen(num));
}
