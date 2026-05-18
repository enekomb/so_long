/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_move_enemy.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marvin <marvin@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/04/14 18:48:42 by marvin            #+#    #+#             */
/*   Updated: 2023/04/14 18:48:42 by marvin           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../so_long.h"

static int	ft_rigth(t_game *game, t_enemy *enemy, int x)
{
	char	right;

	right = game->map[enemy[x].y][enemy[x].x + 1];
	if (right == '0')
	{
		game->map[enemy[x].y][enemy[x].x] = '0';
		game->map[enemy[x].y][++enemy[x].x] = 'X';
		ft_print_game(game);
	}
	if (right != '0')
	{
		game->flag[x] = 1;
	}
	if (right == 'P' && game->collect == 0)
		ft_print_game(game);
	else if (right == 'P')
		ft_game_over(game);
	return (0);
}

static int	ft_left(t_game *game, t_enemy *enemy, int x)
{
	char	left;

	left = game->map[enemy[x].y][enemy[x].x - 1];
	if (left == '0')
	{
		game->map[enemy[x].y][enemy[x].x] = '0';
		game->map[enemy[x].y][--enemy[x].x] = 'X';
		ft_print_game(game);
	}
	if (left != '0')
		game->flag[x] = 0;
	if (left == 'P' && game->collect == 0)
		ft_print_game(game);
	else if (left == 'P')
		ft_game_over(game);
	return (0);
}

static int	ft_move_enemy(t_game *game, t_enemy *enemy)
{
	int	x;

	x = 0;
	while (game->enemy > x)
	{
		if (game->flag[x] == 0)
			ft_rigth(game, enemy, x);
		if (game->flag[x] == 1)
			ft_left(game, enemy, x);
		x++;
	}
	return (0);
}

int	ft_loops(t_game *game)
{

	if (game->enemy > 0)
	{
		game->enemys = malloc((sizeof (int)) * game->enemy * 2);
		ft_enemy_pos(game, game->enemys);
		ft_move_enemy(game, game->enemys);
	}
	return (0);
}
