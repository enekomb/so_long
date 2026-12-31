/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   enemies.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marvin <marvin@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/04/14 18:48:42 by marvin            #+#    #+#             */
/*   Updated: 2026/12/30 15:00:00 by marvin           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../so_long.h"
#include <stdlib.h>
#include <sys/time.h>

#define STEP_MILLISECONDS 160

bool	place_enemies(t_game *game)
{
	int	row;
	int	column;
	int	enemy;

	game->enemies = malloc(sizeof(t_enemy) * (game->map.enemy_count + 1));
	if (!game->enemies)
		return (false);
	enemy = 0;
	row = 0;
	while (row < game->map.row_count)
	{
		column = 0;
		while (column < game->map.column_count)
		{
			if (game->map.rows[row][column] == ENEMY)
				game->enemies[enemy++] = (t_enemy){{row, column}, 1};
			column++;
		}
		row++;
	}
	return (true);
}

void	remove_enemy(t_game *game, t_position position)
{
	int	enemy;

	enemy = 0;
	while (enemy < game->map.enemy_count
		&& (game->enemies[enemy].position.row != position.row
			|| game->enemies[enemy].position.column != position.column))
		enemy++;
	game->map.enemy_count--;
	while (enemy < game->map.enemy_count)
	{
		game->enemies[enemy] = game->enemies[enemy + 1];
		enemy++;
	}
}

/* Returns false, and turns the enemy round, if something is in its way. */
static bool	try_step(t_game *game, t_enemy *enemy)
{
	char *const	row = game->map.rows[enemy->position.row];
	const int	next_column = enemy->position.column + enemy->column_step;
	const char	next_square = row[next_column];

	if (next_square == FLOOR)
	{
		row[enemy->position.column] = FLOOR;
		row[next_column] = ENEMY;
		enemy->position.column = next_column;
		return (true);
	}
	enemy->column_step = -enemy->column_step;
	if (next_square == PLAYER && game->map.collectible_count > 0)
		end_game(game, IMAGE_DEFEAT);
	return (false);
}

/*
** Without a pause they would run as fast as the computer allows.
** A long has 32 bits in some systems, too few for the date in milliseconds.
*/
static bool	is_time_to_step(void)
{
	static long long	last_step;
	struct timeval		time;
	long long			now;

	gettimeofday(&time, NULL);
	now = time.tv_sec * 1000LL + time.tv_usec / 1000;
	if (now - last_step < STEP_MILLISECONDS)
		return (false);
	last_step = now;
	return (true);
}

/* They wait for the first key of the player. */
int	update_enemies(t_game *game)
{
	int	enemy;

	if (!game->has_started || game->is_over || game->map.enemy_count == 0
		|| !is_time_to_step())
		return (0);
	enemy = 0;
	while (enemy < game->map.enemy_count && !game->is_over)
	{
		if (!try_step(game, &game->enemies[enemy]) && !game->is_over)
			try_step(game, &game->enemies[enemy]);
		enemy++;
	}
	if (!game->is_over)
		draw_board(game);
	return (0);
}
