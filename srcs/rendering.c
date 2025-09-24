/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rendering.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jolauwer <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/11 13:01:03 by jolauwer          #+#    #+#             */
/*   Updated: 2025/08/12 14:19:04 by jolauwer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	render_tile(t_game *game, int x, int y, char tile)
{
	void	*img;

	img = NULL;
	if (tile == '1')
		img = game->wall.img;
	else if (tile == '0')
		img = game->floor.img;
	else if (tile == 'P')
		img = game->player_img.img;
	else if (tile == 'C')
		img = game->collectible.img;
	else if (tile == 'E')
		img = game->exit.img;
	if (img)
		mlx_put_image_to_window(game->mlx, game->win, img,
			x * TILE_SIZE, y * TILE_SIZE);
}
