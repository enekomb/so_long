/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_end_game.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marvin <marvin@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/04/14 19:00:54 by marvin            #+#    #+#             */
/*   Updated: 2023/04/14 19:00:54 by marvin           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../so_long.h"

void	ft_free2(char **tab, t_game *game)
{
	int	j;

	j = game->rows;
	while (j-- > 0)
		free(tab[j]);
	tab = NULL;
	free(tab);
}

int	ft_end_game(t_game *game)
{
	ft_free2(game->map, game);
	free(game->flag);
	free(game->enemys);
	if (game->imgs.mlx && game->imgs.window)
	{
		mlx_clear_window(game->imgs.mlx, game->imgs.window);
		mlx_destroy_window(game->imgs.mlx, game->imgs.window);
	}
	exit (0);
}
