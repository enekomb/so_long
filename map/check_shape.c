/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_shape.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emunoz <emunoz@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/15 11:03:43 by emunoz            #+#    #+#             */
/*   Updated: 2026/12/30 15:00:00 by emunoz           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../so_long.h"

static bool	is_rectangular(const t_map *map)
{
	int	row;

	row = 0;
	while (row < map->row_count)
	{
		if (ft_strlen(map->rows[row]) != (size_t)map->column_count)
			return (false);
		row++;
	}
	return (true);
}

static bool	is_only_wall(const char *row)
{
	return (row[ft_strspn(row, "1")] == '\0');
}

static bool	is_closed_by_walls(const t_map *map)
{
	int	row;

	row = 0;
	while (row < map->row_count)
	{
		if (map->rows[row][0] != WALL
			|| map->rows[row][map->column_count - 1] != WALL)
			return (false);
		row++;
	}
	return (is_only_wall(map->rows[0])
		&& is_only_wall(map->rows[map->row_count - 1]));
}

const char	*check_shape(const t_map *map)
{
	if (map->row_count == 0)
		return ("The map is empty");
	if (!is_rectangular(map))
		return ("The map has to be a rectangle");
	if (!is_closed_by_walls(map))
		return ("The map has to be closed by walls");
	return (NULL);
}
