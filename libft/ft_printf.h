/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jolauwer <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/28 13:56:29 by jolauwer          #+#    #+#             */
/*   Updated: 2025/04/28 14:52:51 by jolauwer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include <unistd.h>
# include <stdlib.h>
# include <stdarg.h>

int		ft_putchar_len(char c);
int		ft_putstr_len(char *str);
int		ft_printf(const char *type, ...);
int		ft_convert(va_list args, const char type);
int		ft_hexlen(unsigned int num);
void	ft_puthex(unsigned int num, const char type);
int		ft_hex(unsigned int num, const char type);
int		ft_ptrlen(unsigned long long ptr);
int		ft_putptr(unsigned long long ptr);
int		ft_pointer(unsigned long long ptr);
int		ft_unlen(unsigned int str);
char	*ft_utoa(unsigned int num);
int		ft_unsigned(unsigned int num);
int		ft_putnumb_len(int num);

#endif
