/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jolauwer <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/28 15:06:04 by jolauwer          #+#    #+#             */
/*   Updated: 2025/09/02 14:54:50 by jolauwer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SO_LONG_H
# define SO_LONG_H

# include "../libft/libft.h"
# include "../minilibx-linux/mlx.h"
# include <fcntl.h>
# include <stdlib.h>
# include <unistd.h>
# include <stdio.h>

# define TILE_SIZE 64
# define KEY_ESC 65307
# define KEY_W 119
# define KEY_A 97
# define KEY_S 115
# define KEY_D 100
# define KEY_UP 65362
# define KEY_LEFT 65361
# define KEY_DOWN 65364
# define KEY_RIGHT 65363

# define TRUE 1
# define FALSE 0

// Error messages
# define E_FORMAT "Error\nMap file must have .ber extension\n"
# define E_FILE "Error\nCould not open map file\n"
# define E_EMPTYFILE "Error\nMap file is empty\n"
# define E_MALLOC "Error\nMemory allocation failed\n"
# define E_CHARACTER "Error\nInvalid character in map\n"
# define E_CHARS "Error\nInvalid number of players, exits or collectibles\n"
# define E_MAX "Error\nMap is too wide\n"
# define E_INVALIDMAP "Error\nMap is not rectangular\n"
# define E_WALLS "Error\nMap is not surrounded by walls\n"
# define E_PATH "Error\nNo valid path exists in the map\n"

typedef struct s_img
{
	void	*img;
	char	*addr;
	int		bits_per_pixel;
	int		line_length;
	int		endian;
	int		width;
	int		height;
}	t_img;

typedef struct s_player
{
	int	x;
	int	y;
	int	moves;
}	t_player;

typedef struct s_map
{
	char	**grid;
	int		width;
	int		height;
	int		collectibles;
	int		exit;
	int		players;
}	t_map;

typedef struct s_game
{
	void		*mlx;
	void		*win;
	char		*map_name;
	t_map		map;
	t_player	player;
	t_img		wall;
	t_img		player_img;
	t_img		collectible;
	t_img		exit;
	t_img		floor;
	int			collected;
	int			game_over;
	int			rows;
	int			columns;
	int			c_count;
	int			exit_flag;
	char		**map_2d;
}	t_game;

int		init_game(t_game *game, char *map_file);
int		init_mlx(t_game *game);
int		start_game(t_game *game);
int		read_map(char *file, t_game *game);
int		store_map_lines(char *file, t_game *game);
int		validate_map(t_game *game);
int		check_map_extension(char *file);
int		check_map_rectangular(t_game *game);
int		check_map_walls(t_game *game);
int		check_map_components(t_game *game);
void	ft_validate_file(char *map_path);
char	*ft_read_map(char *map_path);
void	ft_validate_map(char *str_map, t_game *game);
void	ft_validate_characters(char *str_map);
void	ft_amount_of_characters(char *str_map, t_game *game);
void	ft_validate_length(char *str_map);
void	ft_validate_line_length(char *str_map);
void	ft_validate_2dmap(t_game *game);
int		ft_count_strings(char **map_2d);
void	ft_validate_path(t_game *game);
int		ft_count_c(char **map_2d);
void	ft_floodfill(t_game *game, int x, int y, int *count_c);
void	ft_restore(char **map_2d);
int		load_textures(t_game *game);
void	render_map(t_game *game);
void	render_tile(t_game *game, int x, int y, char tile);
int		close_game(t_game *game);
int		handle_keypress(int keycode, t_game *game);
int		move_player(t_game *game, int new_x, int new_y);
int		error_message(char *message);
void	free_game(t_game *game);
int		ft_array_len(char **array);
char	*ft_strjoin_free(char *s1, char *s2);
void	ft_error_message(char *message, int exit_code);
char	*convert_map_to_string(t_game *game);
char	**ft_string_to_2d(char *str_map);
int		store_map_lines(char *file, t_game *game);
void	cleanup_game(t_game *game);

#endif
