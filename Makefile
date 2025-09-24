# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: jolauwer <marvin@42.fr>                    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/09/01 15:44:48 by jolauwer          #+#    #+#              #
#    Updated: 2025/09/01 17:43:45 by jolauwer         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = so_long

CC = cc
CFLAGS = -Wall -Wextra -Werror -g
MLX_FLAGS = -Lminilibx-linux -lmlx -lXext -lX11 -lm

SRCS = srcs/main.c srcs/game_init.c srcs/player_movement.c srcs/graphics.c \
       srcs/rendering.c srcs/utils.c srcs/utils2.c srcs/read_map.c srcs/validate_map.c \
       srcs/validate_map2.c srcs/validate_path.c srcs/string_to_2d.c srcs/map_checks.c \
       srcs/map_io.c

OBJS = $(SRCS:.c=.o)

LIBFT = libft/libft.a
MLX = minilibx-linux/libmlx.a

all: $(MLX) $(LIBFT) $(NAME)

$(NAME): $(OBJS) $(LIBFT) $(MLX)
	$(CC) $(CFLAGS) $(OBJS) -L./libft -lft $(MLX_FLAGS) -o $(NAME)

%.o: %.c
	$(CC) $(CFLAGS) -Iincludes -Ilibft -Iminilibx-linux -c $< -o $@

$(LIBFT):
	$(MAKE) -C libft

$(MLX):
	$(MAKE) -C minilibx-linux

clean:
	rm -f $(OBJS)
	$(MAKE) -C libft clean
	$(MAKE) -C minilibx-linux clean

fclean: clean
	rm -f $(NAME)
	$(MAKE) -C libft fclean

re: fclean all

.PHONY: all clean fclean re
