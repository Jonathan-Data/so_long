/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   graphics.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jolauwer <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 14:35:18 by jolauwer          #+#    #+#             */
/*   Updated: 2025/09/01 18:03:12 by jolauwer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"
#include <stdlib.h>

int	load_textures(t_game *game)
{
	int	w;
	int	h;

	game->wall.img = mlx_xpm_file_to_image(game->mlx,
			"srcs/textures/wall.xpm", &w, &h);
	game->player_img.img = mlx_xpm_file_to_image(game->mlx,
			"srcs/textures/player.xpm", &w, &h);
	game->collectible.img = mlx_xpm_file_to_image(game->mlx,
			"srcs/textures/collectible.xpm", &w, &h);
	game->exit.img = mlx_xpm_file_to_image(game->mlx,
			"srcs/textures/exit.xpm", &w, &h);
	game->floor.img = mlx_xpm_file_to_image(game->mlx,
			"srcs/textures/floor.xpm", &w, &h);
	if (!game->wall.img || !game->player_img.img || !game->collectible.img
		|| !game->exit.img || !game->floor.img)
		return (error_message("Texture loading failed"));
	return (1);
}

void	render_map(t_game *game)
{
	int	y;
	int	x;

	y = -1;
	while (++y < game->map.height)
	{
		x = -1;
		while (++x < game->map.width)
			render_tile(game, x, y, game->map.grid[y][x]);
	}
}

int	close_game(t_game *game)
{
	if (game && game->win)
		mlx_destroy_window(game->mlx, game->win);
	if (game && game->mlx)
	{
		if (game->wall.img)
			mlx_destroy_image(game->mlx, game->wall.img);
		if (game->player_img.img)
			mlx_destroy_image(game->mlx, game->player_img.img);
		if (game->collectible.img)
			mlx_destroy_image(game->mlx, game->collectible.img);
		if (game->exit.img)
			mlx_destroy_image(game->mlx, game->exit.img);
		if (game->floor.img)
			mlx_destroy_image(game->mlx, game->floor.img);
		mlx_destroy_display(game->mlx);
		free(game->mlx);
		game->mlx = NULL;
	}
	if (game)
		free_game(game);
	exit(EXIT_SUCCESS);
	return (0);
}
