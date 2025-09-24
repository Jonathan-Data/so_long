/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jolauwer <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/28 15:42:46 by jolauwer          #+#    #+#             */
/*   Updated: 2025/09/01 18:08:02 by jolauwer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	error_message(char *message)
{
	ft_printf("Error\n%s\n", message);
	return (0);
}

void	free_game(t_game *game)
{
	int	i;

	if (game->map.grid)
	{
		i = 0;
		while (i < game->map.height)
		{
			free(game->map.grid[i]);
			i++;
		}
		free(game->map.grid);
	}
	if (game->map_2d && game->map_2d != game->map.grid)
	{
		i = 0;
		while (game->map_2d[i])
		{
			free(game->map_2d[i]);
			i++;
		}
		free(game->map_2d);
	}
}

void	ft_error_message(char *message, int exit_code)
{
	ft_printf("%s", message);
	if (exit_code)
		exit(EXIT_FAILURE);
}

void	cleanup_and_exit(t_game *game, char *message, int exit_code)
{
	if (message)
		error_message(message);
	free_game(game);
	exit(exit_code);
}
