/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_substr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jolauwer <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/17 14:24:57 by jolauwer          #+#    #+#             */
/*   Updated: 2025/04/17 15:37:50 by jolauwer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "libft.h"

char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	char	*dup;
	size_t	j;
	size_t	str_len;

	if (!s)
		return (NULL);
	str_len = ft_strlen(s);
	j = 0;
	if (start >= str_len || len == 0)
		return (ft_strdup(""));
	if (start + len > str_len)
		len = str_len - start;
	dup = (char *)malloc((len + 1) * sizeof(char));
	if (!dup)
		return (NULL);
	while (len != 0)
	{
		dup[j] = s[start];
		start++;
		j++;
		len--;
	}
	dup[j] = '\0';
	return (dup);
}
