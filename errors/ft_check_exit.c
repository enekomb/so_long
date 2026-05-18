/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_check_exit.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emunoz <emunoz@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/15 11:04:53 by emunoz            #+#    #+#             */
/*   Updated: 2023/07/06 17:22:27 by emunoz           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../so_long.h"

static int	fill(char **tab, int x, int y, int flag)
{
	if (tab[y][x] == '1')
		return (flag);
	else if (tab[y][x] == 'X')
		return (flag);
	else if (tab[y][x] == 'E')
	{
		flag++;
		return (flag);
	}
	tab[y][x] = '1';
	flag = fill(tab, x - 1, y, flag);
	flag = fill(tab, x + 1, y, flag);
	flag = fill(tab, x, y - 1, flag);
	flag = fill(tab, x, y + 1, flag);
	return (flag);
}

static int	ft_collectible(t_game *game)
{
	int	i;
	int	j;

	i = 0;
	while (game->map2[i])
	{
		j = 0;
		while (game->map2[i][j])
		{
			if (game->map2[i][j] == 'C')
				return (1);
			j++;
		}
		i++;
	}
	return (0);
}

int	ft_check_exit(t_game *game)
{
	int		flag;

	flag = 0;
	if (fill(game->map2, game->beginx, game->beginy, flag) == 0)
	{
		return (1);
	}
	else if (ft_collectible(game) == 1)
	{
		return (1);
	}
	else
	{
		ft_free2(game->map2, game);
		return (0);
	}
}
