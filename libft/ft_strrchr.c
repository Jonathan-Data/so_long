/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strrchr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jolauwer <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/08 11:27:42 by jolauwer          #+#    #+#             */
/*   Updated: 2025/04/14 14:59:02 by jolauwer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "libft.h"

char	*ft_strrchr(const char *s, int c)
{
	const char		*found;
	unsigned char	uc;

	found = NULL;
	uc = (unsigned char)c;
	while (*s)
	{
		if (*s == uc)
			found = s;
		s++;
	}
	if (uc == '\0')
		return ((char *)s);
	return ((char *)found);
}
