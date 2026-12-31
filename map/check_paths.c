/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_paths.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emunoz <emunoz@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/15 11:04:53 by emunoz            #+#    #+#             */
/*   Updated: 2026/12/30 15:00:00 by emunoz           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../so_long.h"

/*
** Walks from a square to all its neighbours and turns them into walls, so that
** no square is visited twice. The exit and the enemies block the way: the
** player has to reach everything without crossing them.
*/
static void	explore(char **rows, int row, int column, bool *is_exit_found)
{
	const char	square = rows[row][column];

	if (square == EXIT)
		*is_exit_found = true;
	if (square == EXIT || square == WALL || square == ENEMY)
		return ;
	rows[row][column] = WALL;
	explore(rows, row, column - 1, is_exit_found);
	explore(rows, row, column + 1, is_exit_found);
	explore(rows, row - 1, column, is_exit_found);
	explore(rows, row + 1, column, is_exit_found);
}

static bool	has_collectibles(char **rows)
{
	while (*rows)
	{
		if (ft_strchr(*rows, COLLECTIBLE))
			return (true);
		rows++;
	}
	return (false);
}

const char	*check_paths(const t_map *map)
{
	char	**rows;
	bool	is_exit_found;
	bool	is_something_left;

	rows = copy_rows(map);
	if (!rows)
		return ("There is not enough memory");
	is_exit_found = false;
	explore(rows, map->player.row, map->player.column, &is_exit_found);
	is_something_left = has_collectibles(rows);
	free_rows(rows);
	if (!is_exit_found)
		return ("The player cannot reach the exit");
	if (is_something_left)
		return ("The player cannot collect everything");
	return (NULL);
}
