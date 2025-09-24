/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   game_init.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jolauwer <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/28 15:41:31 by jolauwer          #+#    #+#             */
/*   Updated: 2025/09/01 16:08:03 by jolauwer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "so_long.h"

int	init_game(t_game *game, char *map_file)
{
	ft_memset(game, 0, sizeof(t_game));
	game->map.grid = NULL;
	game->map.width = 0;
	game->map.height = 0;
	game->map.collectibles = 0;
	game->map.exit = 0;
	game->map.players = 0;
	game->player.x = 0;
	game->player.y = 0;
	game->player.moves = 0;
	game->collected = 0;
	game->game_over = 0;
	game->map_name = map_file;
	if (!read_map(map_file, game))
		return (0);
	if (!validate_map(game))
		return (0);
	printf("Total collectibles: %d\n", game->map.collectibles);
	return (1);
}

int	init_mlx(t_game *game)
{
	game->mlx = mlx_init();
	if (!game->mlx)
		return (0);
	game->win = mlx_new_window(game->mlx, game->map.width * TILE_SIZE,
			game->map.height * TILE_SIZE, "so_long");
	if (!game->win)
		return (0);
	if (!load_textures(game))
		return (0);
	render_map(game);
	mlx_hook(game->win, 2, 1L << 0, handle_keypress, game);
	mlx_hook(game->win, 17, 1L << 17, close_game, game);
	return (1);
}

int	start_game(t_game *game)
{
	if (!init_mlx(game))
		return (0);
	mlx_loop(game->mlx);
	return (1);
}
