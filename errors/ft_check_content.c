/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_check_content.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emunoz <emunoz@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/15 13:30:54 by emunoz            #+#    #+#             */
/*   Updated: 2023/04/05 17:36:50 by emunoz           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../so_long.h"

static int	ft_content_1(t_game *game, int c)
{
	int	i;
	int	j;

	i = 0;
	j = 0;
	while (i < c)
	{
		while (game->map[i][j] != '\0')
		{
			if (game->map[i][j] != '1' && game->map[i][j] != '0'
			&& game->map[i][j] != 'P' && game->map[i][j] != 'C'
			&& game->map[i][j] != 'E' && game->map[i][j] != 'X')
				return (1);
			j++;
		}
		j = 0;
		i++;
	}
	return (0);
}

static int	ft_content_2(t_game *game, int c)
{
	int	i;
	int	j;

	game->collect = 0;
	game->enemy = 0;
	game->exit = 0;
	i = 0;
	j = 0;
	while (i < c)
	{
		while (game->map[i][j] != '\0')
		{
			if (game->map[i][j] == 'C')
				game->collect++;
			else if (game->map[i][j] == 'E')
				game->exit++;
			else if (game->map[i][j] == 'X')
				game->enemy++;
			j++;
		}
		j = 0;
		i++;
	}
	return (0);
}

static int	ft_content_3(t_game *game, int c)
{
	int	i;
	int	j;

	i = 0;
	j = 0;
	while (i < c)
	{
		while (game->map[i][j] != '\0')
		{
			if (game->map[i][j] == 'P')
			{
				game->player++;
				game->beginx = j;
				game->beginy = i;
			}
			j++;
		}
		j = 0;
		i++;
	}
	return (0);
}

int	ft_check_content(t_game *game)
{
	int		c;

	c = game->rows;
	if (ft_content_1(game, c) == 1)
		return (1);
	if (ft_content_2(game, c) == 1)
		return (1);
	if (ft_content_3(game, c) == 1)
		return (1);
	else
		return (0);
}
