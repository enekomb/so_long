/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   window.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emunoz <emunoz@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/21 11:00:19 by emunoz            #+#    #+#             */
/*   Updated: 2026/12/30 15:00:00 by emunoz           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../so_long.h"
#include "../mlx_linux/mlx.h"
#include <stdlib.h>

/* In the order of t_image. */
static const char	*get_image_path(t_image image)
{
	static const char	*paths[IMAGE_COUNT] = {
		"./textures/floor.xpm",
		"./textures/wall.xpm",
		"./textures/collectible.xpm",
		"./textures/enemy.xpm",
		"./textures/enemy_edible.xpm",
		"./textures/exit_closed.xpm",
		"./textures/exit_open.xpm",
		"./textures/player_start.xpm",
		"./textures/player_up.xpm",
		"./textures/player_down.xpm",
		"./textures/player_left.xpm",
		"./textures/player_right.xpm",
		"./textures/victory.xpm",
		"./textures/defeat.xpm"
	};

	return (paths[image]);
}

static bool	load_images(t_game *game)
{
	int	image;
	int	width;
	int	height;

	image = 0;
	while (image < IMAGE_COUNT)
	{
		game->images[image] = mlx_xpm_file_to_image(game->mlx,
				(char *)get_image_path(image), &width, &height);
		if (!game->images[image])
			return (false);
		image++;
	}
	return (true);
}

/* Below the map there is one more row, for the number of movements. */
bool	open_window(t_game *game)
{
	game->player_image = IMAGE_PLAYER_START;
	game->mlx = mlx_init();
	if (!game->mlx || !load_images(game))
		return (false);
	game->window = mlx_new_window(game->mlx,
			game->map.column_count * SQUARE_SIZE,
			(game->map.row_count + 1) * SQUARE_SIZE, "so_long");
	return (game->window != NULL);
}

void	free_game(t_game *game)
{
	int	image;

	free_rows(game->map.rows);
	free(game->enemies);
	if (!game->mlx)
		return ;
	image = 0;
	while (image < IMAGE_COUNT)
	{
		if (game->images[image])
			mlx_destroy_image(game->mlx, game->images[image]);
		image++;
	}
	if (game->window)
		mlx_destroy_window(game->mlx, game->window);
	mlx_destroy_display(game->mlx);
	free(game->mlx);
}

int	close_game(t_game *game)
{
	free_game(game);
	exit(EXIT_SUCCESS);
}
