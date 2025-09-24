/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_io.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jolauwer <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 17:45:00 by jolauwer          #+#    #+#             */
/*   Updated: 2025/09/01 17:43:36 by jolauwer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static void	trim_newlines(t_game *game)
{
	int	i;
	int	len;

	i = 0;
	while (i < game->map.height)
	{
		len = ft_strlen(game->map.grid[i]);
		if (len > 0 && game->map.grid[i][len - 1] == '\n')
		{
			game->map.grid[i][len - 1] = '\0';
			if (i == 0)
				game->map.width = len - 1;
		}
		else if (i == 0)
			game->map.width = len;
		i++;
	}
}

static int	get_line_and_store(int fd, t_game *game)
{
	char	*line;
	int		i;

	i = 0;
	line = get_next_line(fd);
	while (i < game->map.height && line)
	{
		game->map.grid[i++] = line;
		line = get_next_line(fd);
	}
	game->map.grid[i] = NULL;
	return (1);
}

int	store_map_lines(char *file, t_game *game)
{
	int	fd;

	fd = open(file, O_RDONLY);
	game->map.grid = malloc(sizeof(char *) * (game->map.height + 1));
	if (!game->map.grid)
		return (error_message("Malloc failed"));
	if (!get_line_and_store(fd, game))
	{
		close(fd);
		return (0);
	}
	close(fd);
	trim_newlines(game);
	return (1);
}
