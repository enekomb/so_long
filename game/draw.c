/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emunoz <emunoz@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/14 12:19:39 by emunoz            #+#    #+#             */
/*   Updated: 2026/12/30 15:00:00 by emunoz           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../so_long.h"
#include "../mlx_linux/mlx.h"

#define TEXT_COLOR 0xa963ad
#define TEXT_BASELINE 20
#define CHARACTER_WIDTH 6
#define ENDING_SIZE 64
#define MOVE_LABEL "Movements:"
#define MOVE_LABEL_LENGTH 10
#define ENDING_TEXT "Press (ESC) or (X) to leave"
#define ENDING_TEXT_LENGTH 27
#define MAX_DIGITS 11

/* With everything collected the exit opens and the enemies can be eaten. */
static t_image	choose_image(const t_game *game, char square)
{
	const bool	is_all_collected = game->map.collectible_count == 0;

	if (square == WALL)
		return (IMAGE_WALL);
	if (square == COLLECTIBLE)
		return (IMAGE_COLLECTIBLE);
	if (square == PLAYER)
		return (game->player_image);
	if (square == EXIT && is_all_collected)
		return (IMAGE_EXIT_OPEN);
	if (square == EXIT)
		return (IMAGE_EXIT_CLOSED);
	if (square == ENEMY && is_all_collected)
		return (IMAGE_ENEMY_EDIBLE);
	if (square == ENEMY)
		return (IMAGE_ENEMY);
	return (IMAGE_FLOOR);
}

void	draw_board(const t_game *game)
{
	int		row;
	int		column;
	t_image	image;

	row = 0;
	while (row < game->map.row_count)
	{
		column = 0;
		while (column < game->map.column_count)
		{
			image = choose_image(game, game->map.rows[row][column]);
			mlx_put_image_to_window(game->mlx, game->window,
				game->images[image], column * SQUARE_SIZE, row * SQUARE_SIZE);
			column++;
		}
		row++;
	}
}

void	draw_move_count(const t_game *game)
{
	const int	center = game->map.column_count * SQUARE_SIZE / 2;
	const int	y = game->map.row_count * SQUARE_SIZE + TEXT_BASELINE;
	char		digits[MAX_DIGITS + 1];
	char		*number;

	number = number_to_text(game->move_count, digits + MAX_DIGITS);
	mlx_string_put(game->mlx, game->window,
		center - MOVE_LABEL_LENGTH * CHARACTER_WIDTH, y,
		TEXT_COLOR, MOVE_LABEL);
	mlx_string_put(game->mlx, game->window,
		center + CHARACTER_WIDTH, y, TEXT_COLOR, number);
}

void	draw_ending(const t_game *game, t_image result)
{
	const int	center = game->map.column_count * SQUARE_SIZE / 2;
	const int	middle = game->map.row_count * SQUARE_SIZE / 2;

	mlx_clear_window(game->mlx, game->window);
	mlx_put_image_to_window(game->mlx, game->window, game->images[result],
		center - ENDING_SIZE / 2, middle - ENDING_SIZE / 2);
	mlx_string_put(game->mlx, game->window,
		center - ENDING_TEXT_LENGTH * CHARACTER_WIDTH / 2,
		middle + ENDING_SIZE / 2 + TEXT_BASELINE, TEXT_COLOR, ENDING_TEXT);
}
