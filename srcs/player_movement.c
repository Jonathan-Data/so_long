/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_movement.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jolauwer <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 15:10:47 by jolauwer          #+#    #+#             */
/*   Updated: 2025/09/01 18:04:33 by jolauwer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "so_long.h"

static int	handle_movement(int keycode, t_game *game)
{
	if (keycode == KEY_W || keycode == KEY_UP)
		move_player(game, game->player.x, game->player.y - 1);
	else if (keycode == KEY_S || keycode == KEY_DOWN)
		move_player(game, game->player.x, game->player.y + 1);
	else if (keycode == KEY_A || keycode == KEY_LEFT)
		move_player(game, game->player.x - 1, game->player.y);
	else if (keycode == KEY_D || keycode == KEY_RIGHT)
		move_player(game, game->player.x + 1, game->player.y);
	else
		return (0);
	return (1);
}

int	handle_keypress(int keycode, t_game *game)
{
	if (keycode == KEY_ESC)
		close_game(game);
	if (game->game_over)
		return (0);
	handle_movement(keycode, game);
	return (0);
}

static int	handle_collectible(t_game *game, int new_x, int new_y)
{
	if (game->map.grid[new_y][new_x] == 'C')
	{
		game->collected++;
		game->map.grid[new_y][new_x] = '0';
	}
	return (1);
}

static int	handle_exit(t_game *game, int new_x, int new_y)
{
	if (game->map.grid[new_y][new_x] == 'E')
	{
		if (game->collected == game->map.collectibles)
		{
			ft_printf("You won in %d moves!\n", ++game->player.moves);
			close_game(game);
			return (1);
		}
		else
		{
			ft_printf("You need to collect all items first! (%d/%d)\n",
				game->collected, game->map.collectibles);
			return (0);
		}
	}
	return (1);
}

int	move_player(t_game *game, int new_x, int new_y)
{
	if (game->map.grid[new_y][new_x] == '1')
		return (0);
	if (!handle_collectible(game, new_x, new_y))
		return (0);
	if (!handle_exit(game, new_x, new_y))
		return (0);
	game->map.grid[game->player.y][game->player.x] = '0';
	game->player.x = new_x;
	game->player.y = new_y;
	game->map.grid[new_y][new_x] = 'P';
	ft_printf("Moves: %d\n", ++game->player.moves);
	render_map(game);
	return (1);
}
