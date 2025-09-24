/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validate_map.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jolauwer <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 17:16:33 by jolauwer          #+#    #+#             */
/*   Updated: 2025/09/01 18:03:47 by jolauwer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	ft_count_strings(char **map_2d)
{
	int	count;

	count = 0;
	while (map_2d[count] != NULL)
		count++;
	return (count);
}

void	ft_validate_2dmap(t_game *game)
{
	int	x;
	int	y;

	y = 0;
	game->rows = ft_count_strings(game->map_2d);
	game->columns = ft_strlen(game->map_2d[0]);
	while (y < game->rows)
	{
		x = 0;
		while (x < game->columns)
		{
			if ((x == 0 || x == game->columns - 1 || y == 0
					|| y == game->rows - 1) && game->map_2d[y][x] != '1')
				ft_error_message(E_WALLS, TRUE);
			x++;
		}
		y++;
	}
}

int	validate_map(t_game *game)
{
	char	*str_map;

	if (!check_map_extension(game->map_name))
		return (error_message("Map must be .ber file"));
	str_map = convert_map_to_string(game);
	if (!str_map)
		return (error_message("Failed to convert map to string"));
	ft_validate_map(str_map, game);
	free(str_map);
	if (!check_map_rectangular(game))
		return (error_message("Map is not rectangular"));
	if (!check_map_walls(game))
		return (error_message("Map not surrounded by walls"));
	if (!check_map_components(game))
		return (error_message("Invalid map components"));
	game->map_2d = game->map.grid;
	game->rows = game->map.height;
	game->columns = game->map.width;
	ft_validate_path(game);
	return (1);
}
