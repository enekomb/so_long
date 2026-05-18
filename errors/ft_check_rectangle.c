/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_check_rectangle.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emunoz <emunoz@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/15 11:04:19 by emunoz            #+#    #+#             */
/*   Updated: 2023/04/20 17:34:30 by emunoz           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../so_long.h"

int	ft_check_rectangle(t_game *game)
{
	int	x;
	int	i;

	x = 1;
	i = 0;
	game->colums = 0;
	if (!game->map)
		return (1);
	while (game->map[0][game->colums] != '\0')
		game->colums++;
	while (i < game->rows)
	{
		while (game->map[i][x] != '\0')
			x++;
		if (x != game->colums)
			return (1);
		x = 0;
		i++;
	}
	return (0);
}
