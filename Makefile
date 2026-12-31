# **************************************************************************** #
#                                                                              #
#                                                          :::      ::::::::   #
#   Makefile                                             :+:      :+:    :+:   #
#                                                      +:+ +:+         +:+     #
#   By: emunoz <emunoz@student.42.fr>                +#+  +:+       +#+        #
#                                                  +#+#+#+#+#+   +#+           #
#   Created: 2024/02/21 12:00:00 by emunoz              #+#    #+#             #
#   Updated: 2026/12/30 15:00:00 by emunoz             ###   ########.fr       #
#                                                                              #
# **************************************************************************** #

NAME		= so_long
# The headers of MiniLibX are older than C23, which new compilers use when nothing is said.
CC			= cc -std=gnu17
CFLAGS		= -Wall -Wextra -Werror
MLX			= mlx_linux/libmlx_Linux.a
LIBRARIES	= $(MLX) -lXext -lX11 -lm -lz
BUILD		= build
SOURCES		= main.c \
			  game/draw.c \
			  game/enemies.c \
			  game/player.c \
			  game/window.c \
			  libft/memory.c \
			  libft/output.c \
			  libft/read_file.c \
			  libft/strings.c \
			  map/check_content.c \
			  map/check_paths.c \
			  map/check_shape.c \
			  map/load_map.c \
			  map/rows.c
OBJECTS		= $(SOURCES:%.c=$(BUILD)/%.o)

all: $(NAME)

$(NAME): $(OBJECTS) $(MLX)
	$(CC) $(CFLAGS) $(OBJECTS) $(LIBRARIES) -o $@

$(BUILD)/%.o: %.c so_long.h libft/libft.h
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -c $< -o $@

$(MLX):
	$(MAKE) -C mlx_linux CC="$(CC)"

test: $(NAME)
	bash test/test_maps.sh

clean:
	rm -rf $(BUILD)
	-$(MAKE) -C mlx_linux clean

fclean: clean
	rm -f $(NAME)

re: fclean
	$(MAKE) all

.PHONY: all test clean fclean re
