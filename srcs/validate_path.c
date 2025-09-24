/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validate_path.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jolauwer <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 17:17:21 by jolauwer          #+#    #+#             */
/*   Updated: 2025/09/01 17:50:39 by jolauwer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	ft_count_c(char **map_2d)
{
	int	x;
	int	y;
	int	count_c;

	y = 0;
	count_c = 0;
	while (map_2d[y])
	{
		x = 0;
		while (map_2d[y][x])
		{
			if (map_2d[y][x] == 'C')
				count_c++;
			x++;
		}
		y++;
	}
	return (count_c);
}

void	ft_floodfill(t_game *game, int x, int y, int *count_c)
{
	if (x < 0 || x >= game->columns || y < 0 || y >= game->rows
		|| game->map_2d[y][x] == '1' || game->map_2d[y][x] == 'c'
		|| game->map_2d[y][x] == 'o' || game->map_2d[y][x] == 'e')
	{
		if (game->map_2d[y][x] == 'E')
			game->exit_flag = TRUE;
		return ;
	}
	if (game->map_2d[y][x] == 'C')
	{
		(*count_c)--;
		game->map_2d[y][x] = 'c';
	}
	else if (game->map_2d[y][x] == '0')
		game->map_2d[y][x] = 'o';
	else if (game->map_2d[y][x] == 'E')
	{
		game->exit_flag = TRUE;
		game->map_2d[y][x] = 'e';
		return ;
	}
	ft_floodfill(game, x, y + 1, count_c);
	ft_floodfill(game, x, y - 1, count_c);
	ft_floodfill(game, x + 1, y, count_c);
	ft_floodfill(game, x - 1, y, count_c);
}

void	ft_restore(char **map_2d)
{
	int	x;
	int	y;

	y = 0;
	while (map_2d[y])
	{
		x = 0;
		while (map_2d[y][x])
		{
			if (map_2d[y][x] == 'c')
				map_2d[y][x] = 'C';
			else if (map_2d[y][x] == 'e')
				map_2d[y][x] = 'E';
			else if (map_2d[y][x] == 'o')
				map_2d[y][x] = '0';
			x++;
		}
		y++;
	}
}

void	ft_validate_path(t_game *game)
{
	int	x;
	int	y;
	int	count_c;

	y = 0;
	count_c = ft_count_c(game->map_2d);
	game->exit_flag = FALSE;
	while (y < game->rows)
	{
		x = 0;
		while (x < game->columns)
		{
			if (game->map_2d[y][x] == 'P')
			{
				ft_floodfill(game, x, y, &count_c);
				if (count_c != 0 || game->exit_flag == FALSE)
					ft_error_message(E_PATH, TRUE);
				ft_restore(game->map_2d);
				return ;
			}
			x++;
		}
		y++;
	}
}
