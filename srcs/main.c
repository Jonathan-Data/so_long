/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jolauwer <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/28 15:05:50 by jolauwer          #+#    #+#             */
/*   Updated: 2025/09/02 14:54:29 by jolauwer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static int	check_arguments(int argc)
{
	if (argc != 2)
	{
		error_message("Wrong number of arguments");
		return (0);
	}
	return (1);
}

int	main(int argc, char **argv)
{
	t_game	game;

	if (!check_arguments(argc))
		return (1);
	if (!check_map_extension(argv[1]))
	{
		error_message("Invalid map extension");
		return (1);
	}
	if (!init_game(&game, argv[1]))
	{
		cleanup_game(&game);
		return (1);
	}
	start_game(&game);
	cleanup_game(&game);
	return (0);
}
