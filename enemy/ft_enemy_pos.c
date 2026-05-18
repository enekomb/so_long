/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_enemy_pos.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emunoz <emunoz@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/04/06 19:18:19 by emunoz            #+#    #+#             */
/*   Updated: 2023/07/06 17:25:40 by emunoz           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../so_long.h"

void	ft_enemy_pos(t_game *game, t_enemy *enemy)
{
	int		i;
	int		j;
	int		x;

	i = 0;
	x = 0;
	while (game->map[i])
	{
		j = 0;
		while (game->map[i][j])
		{
			if (game->map[i][j] == 'X')
			{
				enemy[x].x = j;
				enemy[x].y = i;
				x++;
			}
			j++;
		}
		i++;
	}
}

void	ft_flag_maker(t_game *game)
{
	int	x;

	x = 0;
	game->flag = malloc((sizeof (int)) * game->enemy + 1);
	while (game->enemy > x)
		game->flag[x++] = 0;
}
