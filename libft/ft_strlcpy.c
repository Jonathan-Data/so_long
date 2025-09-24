/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strlcpy.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jolauwer <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/08 11:27:13 by jolauwer          #+#    #+#             */
/*   Updated: 2025/04/08 11:27:15 by jolauwer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "libft.h"

size_t	ft_strlcpy(char *dst, const char *src, size_t dstsize)
{
	unsigned int	i;
	const char		*buffer;
	unsigned int	length;

	i = 0;
	length = 0;
	buffer = src;
	while (buffer[i] != '\0')
		i++;
	length = i;
	if (dstsize == 0)
		return (length);
	i = 0;
	while (i < length && i < (dstsize - 1) && dstsize != 0)
	{
		dst[i] = buffer[i];
		i++;
	}
	dst[i] = '\0';
	return (length);
}
