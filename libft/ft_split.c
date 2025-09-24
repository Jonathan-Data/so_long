/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jolauwer <jolauwer@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/17 16:19:43 by jolauwer          #+#    #+#             */
/*   Updated: 2025/04/17 17:08:43 by jolauwer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "libft.h"

static int	word(const char *str, char c)
{
	int	counter;
	int	warn;

	counter = 0;
	warn = 0;
	while (*str)
	{
		if (*str != c && warn == 0)
		{
			warn = 1;
			counter++;
		}
		else if (*str == c)
			warn = 0;
		str++;
	}
	return (counter);
}

static char	*copy_word(const char *str, int start, int end)
{
	char	*rtn;
	int		i;

	rtn = (char *)malloc(sizeof(char) * ((end - start) + 1));
	if (!rtn)
		return (NULL);
	i = 0;
	while (start < end)
		rtn[i++] = str[start++];
	rtn[i] = 0;
	return (rtn);
}

static int	len(const char *str)
{
	int	i;

	i = 0;
	while (str[i])
		i++;
	return (i);
}

char	**ft_split(char const *s, char c)
{
	char	**out;
	int		i;
	int		start;
	int		j;

	if (!s)
		return (NULL);
	out = (char **)malloc(sizeof(char *) * (word(s, c) + 1));
	if (!out)
		return (NULL);
	start = -1;
	i = -1;
	j = 0;
	while (++i <= len(s))
	{
		if (s[i] != c && start < 0)
			start = i;
		else if (start >= 0 && (s[i] == c || i == len(s)))
		{
			out[j++] = copy_word(s, start, i);
			start = -1;
		}
	}
	out[j] = 0;
	return (out);
}
