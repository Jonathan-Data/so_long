/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   read_map.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jolauwer <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 17:16:04 by jolauwer          #+#    #+#             */
/*   Updated: 2025/09/01 17:45:40 by jolauwer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "so_long.h"

static int	read_map_lines(char *file, t_game *game);
static int	get_line_and_count(int fd, t_game *game);

int	read_map(char *file, t_game *game)
{
	if (!read_map_lines(file, game))
		return (0);
	if (!store_map_lines(file, game))
		return (0);
	return (1);
}

static int	read_map_lines(char *file, t_game *game)
{
	int	fd;

	fd = open(file, O_RDONLY);
	if (fd < 0)
		return (error_message("Failed to open map file"));
	game->map.height = 0;
	if (!get_line_and_count(fd, game))
	{
		close(fd);
		return (0);
	}
	close(fd);
	if (game->map.height == 0)
		return (error_message("Empty map"));
	return (1);
}

static int	get_line_and_count(int fd, t_game *game)
{
	char	*line;

	line = get_next_line(fd);
	while (line)
	{
		game->map.height++;
		free(line);
		line = get_next_line(fd);
	}
	return (1);
}

void	ft_validate_file(char *map_path)
{
	int	end;

	end = ft_strlen(map_path) - 1;
	if (end < 3)
		ft_error_message(E_FORMAT, TRUE);
	if (map_path[end] != 'r' || map_path[end - 1] != 'e'
		|| map_path[end - 2] != 'b' || map_path[end - 3] != '.')
		ft_error_message(E_FORMAT, TRUE);
}

char	*ft_read_map(char *map_path)
{
	char	*str_map;
	int		fd;
	char	c;
	int		count;

	count = 0;
	ft_validate_file(map_path);
	fd = open(map_path, O_RDONLY);
	if (fd < 0)
		ft_error_message(E_FILE, TRUE);
	while (read(fd, &c, 1) == 1)
		count++;
	if (count == 0)
		ft_error_message(E_EMPTYFILE, TRUE);
	str_map = (char *)malloc(sizeof(char) * (count + 1));
	if (!str_map)
		ft_error_message(E_MALLOC, TRUE);
	close(fd);
	fd = open(map_path, O_RDONLY);
	read(fd, str_map, count);
	str_map[count] = '\0';
	close(fd);
	return (str_map);
}
