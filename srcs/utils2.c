/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils2.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jolauwer <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 17:31:10 by jolauwer          #+#    #+#             */
/*   Updated: 2025/09/02 14:55:52 by jolauwer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	ft_array_len(char **array)
{
	int	i;

	i = 0;
	while (array[i])
		i++;
	return (i);
}

char	*ft_strjoin_free(char *s1, char *s2)
{
	char	*result;

	result = ft_strjoin(s1, s2);
	free(s1);
	return (result);
}

static char	*add_line_to_result(char *result, char *line, int is_last_line)
{
	char	*temp;

	temp = ft_strjoin(result, line);
	free(result);
	if (!temp)
		return (NULL);
	if (!is_last_line)
	{
		result = ft_strjoin(temp, "\n");
		free(temp);
		if (!result)
			return (NULL);
		return (result);
	}
	return (temp);
}

char	*convert_map_to_string(t_game *game)
{
	char	*result;
	int		i;

	result = ft_strdup("");
	if (!result)
		return (NULL);
	i = 0;
	while (i < game->map.height)
	{
		result = add_line_to_result(result, game->map.grid[i],
				i == game->map.height - 1);
		if (!result)
			return (NULL);
		i++;
	}
	return (result);
}
