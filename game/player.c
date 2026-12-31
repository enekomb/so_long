/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emunoz <emunoz@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/22 11:50:59 by emunoz            #+#    #+#             */
/*   Updated: 2026/12/30 15:00:00 by emunoz           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../so_long.h"
#include "../mlx_linux/mlx.h"

#define KEY_ESCAPE 65307
#define KEY_UP 65362
#define KEY_DOWN 65364
#define KEY_LEFT 65361
#define KEY_RIGHT 65363

static void	enter_square(t_game *game, t_position next)
{
	const char	square = game->map.rows[next.row][next.column];

	game->map.rows[game->map.player.row][game->map.player.column] = FLOOR;
	game->map.rows[next.row][next.column] = PLAYER;
	game->map.player = next;
	game->move_count++;
	if (square == COLLECTIBLE)
		game->map.collectible_count--;
	if (square == ENEMY && game->map.collectible_count > 0)
		end_game(game, IMAGE_DEFEAT);
	else if (square == ENEMY)
		remove_enemy(game, next);
}

static void	move_player(t_game *game, int row_step, int column_step)
{
	const t_position	next = {game->map.player.row + row_step,
		game->map.player.column + column_step};
	const char			square = game->map.rows[next.row][next.column];

	if (square == EXIT && game->map.collectible_count == 0)
		end_game(game, IMAGE_VICTORY);
	else if (square != WALL && square != EXIT)
		enter_square(game, next);
	if (game->is_over)
		return ;
	mlx_clear_window(game->mlx, game->window);
	draw_board(game);
	draw_move_count(game);
}

void	end_game(t_game *game, t_image result)
{
	game->is_over = true;
	draw_ending(game, result);
}

static void	turn_player(t_game *game, t_image player_image)
{
	game->player_image = player_image;
	if (player_image == IMAGE_PLAYER_UP)
		move_player(game, -1, 0);
	else if (player_image == IMAGE_PLAYER_DOWN)
		move_player(game, 1, 0);
	else if (player_image == IMAGE_PLAYER_LEFT)
		move_player(game, 0, -1);
	else if (player_image == IMAGE_PLAYER_RIGHT)
		move_player(game, 0, 1);
}

int	handle_key(int key, t_game *game)
{
	if (key == KEY_ESCAPE)
		close_game(game);
	if (game->is_over)
		return (0);
	game->has_started = true;
	if (key == KEY_UP || key == 'w')
		turn_player(game, IMAGE_PLAYER_UP);
	else if (key == KEY_DOWN || key == 's')
		turn_player(game, IMAGE_PLAYER_DOWN);
	else if (key == KEY_LEFT || key == 'a')
		turn_player(game, IMAGE_PLAYER_LEFT);
	else if (key == KEY_RIGHT || key == 'd')
		turn_player(game, IMAGE_PLAYER_RIGHT);
	return (0);
}
