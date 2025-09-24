/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_checks.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jolauwer <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 15:11:25 by jolauwer          #+#    #+#             */
/*   Updated: 2025/09/01 17:54:05 by jolauwer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	check_map_extension(char *file)
{
	char	*dot;

	if (!file)
		return (0);
	dot = ft_strrchr(file, '.');
	if (!dot || ft_strncmp(dot, ".ber", 4) != 0)
		return (0);
	return (1);
}

int	check_map_rectangular(t_game *game)
{
	int	i;

	if (!game->map.grid || game->map.height == 0)
		return (0);
	i = 1;
	while (i < game->map.height)
	{
		if ((int)ft_strlen(game->map.grid[i]) != game->map.width)
			return (0);
		i++;
	}
	return (1);
}

int	check_map_walls(t_game *game)
{
	int	x;
	int	y;

	x = 0;
	while (x < game->map.width)
	{
		if (game->map.grid[0][x] != '1'
			|| game->map.grid[game->map.height - 1][x] != '1')
			return (0);
		x++;
	}
	y = 1;
	while (y < game->map.height - 1)
	{
		if (game->map.grid[y][0] != '1'
			|| game->map.grid[y][game->map.width - 1] != '1')
			return (0);
		y++;
	}
	return (1);
}

static void	process_tile_component(t_game *game, int components[3],
		int x, int y)
{
	if (game->map.grid[y][x] == 'P')
	{
		components[0]++;
		game->player.x = x;
		game->player.y = y;
	}
	else if (game->map.grid[y][x] == 'E')
		components[1]++;
	else if (game->map.grid[y][x] == 'C')
	{
		components[2]++;
		game->map.collectibles++;
	}
	else if (game->map.grid[y][x] != '0' && game->map.grid[y][x] != '1')
		components[0] = -1;
}

int	check_map_components(t_game *game)
{
	int	components[3];
	int	y;
	int	x;

	ft_bzero(components, sizeof(int) * 3);
	y = -1;
	while (++y < game->map.height)
	{
		x = -1;
		while (++x < game->map.width)
		{
			process_tile_component(game, components, x, y);
			if (components[0] == -1)
				return (0);
		}
	}
	game->map.collectibles = components[2];
	return (components[0] == 1 && components[1] == 1 && components[2] >= 1);
}
