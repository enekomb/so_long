/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_content.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emunoz <emunoz@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/15 13:30:54 by emunoz            #+#    #+#             */
/*   Updated: 2026/12/30 15:00:00 by emunoz           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../so_long.h"

/* Returns false if the character is not valid in a map. */
static bool	count_square(t_map *map, int row, int column)
{
	const char	square = map->rows[row][column];

	if (square == COLLECTIBLE)
		map->collectible_count++;
	else if (square == ENEMY)
		map->enemy_count++;
	else if (square == EXIT)
		map->exit_count++;
	else if (square == PLAYER)
	{
		map->player_count++;
		map->player = (t_position){row, column};
	}
	else if (square != FLOOR && square != WALL)
		return (false);
	return (true);
}

/* Also leaves the counts and the position of the player in the map. */
const char	*check_content(t_map *map)
{
	int	row;
	int	column;

	row = 0;
	while (row < map->row_count)
	{
		column = 0;
		while (column < map->column_count)
		{
			if (!count_square(map, row, column))
				return ("The map can only have the characters 01CEPX");
			column++;
		}
		row++;
	}
	if (map->player_count != 1)
		return ("The map needs exactly one player");
	if (map->exit_count != 1)
		return ("The map needs exactly one exit");
	if (map->collectible_count == 0)
		return ("The map needs something to collect");
	return (NULL);
}
