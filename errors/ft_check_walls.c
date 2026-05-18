/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_check_walls.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emunoz <emunoz@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/15 11:03:43 by emunoz            #+#    #+#             */
/*   Updated: 2023/04/05 17:36:08 by emunoz           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../so_long.h"

static int	ft_walls_1(t_game *game, int x, int y)
{
	while (x > 0)
	{
		if (game->map[y - 1][x - 1] != '1')
			return (1);
		x--;
	}
	while (y > 0)
	{
		if (game->map[y - 1][x] != '1')
			return (1);
		y--;
	}
	return (0);
}

int	ft_check_walls(t_game *game)
{
	int	y;
	int	x;

	y = 0;
	x = 0;
	while (x != game->colums)
	{
		if (game->map[y][x] != '1')
			return (1);
		x++;
	}
	while (y != game->rows)
	{
		if (game->map[y][x - 1] != '1')
			return (1);
		y++;
	}
	return (ft_walls_1(game, x, y));
}
