/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_movements.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emunoz <emunoz@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/22 11:50:59 by emunoz            #+#    #+#             */
/*   Updated: 2023/04/05 19:40:38 by emunoz           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../so_long.h"

int	ft_move_up(t_game *game)
{
	char	next;

	next = game->map[game->beginy - 1][game->beginx];
	ft_mlx_xpm_file_to_img(&game->imgs.p, "./imgs/p_up.xpm", game);
	if (next == '0' || next == 'C' || next == 'X')
	{
		game->map[game->beginy][game->beginx] = '0';
		game->map[--game->beginy][game->beginx] = 'P';
		game->move++;
		if (next == 'C')
			game->collect--;
		if (game->collect == 0)
		{
			ft_change_imgs(game);
			if (next == 'X')
				game->enemy--;
		}
		else if (next == 'X')
			return (ft_game_over(game));
	}
	else if (next == 'E' && game->collect == 0)
		return (ft_game_win(game));
	mlx_clear_window(game->imgs.mlx, game->imgs.window);
	ft_print_game(game);
	return (0);
}

int	ft_move_down(t_game *game)
{
	char	next;

	next = game->map[game->beginy + 1][game->beginx];
	ft_mlx_xpm_file_to_img(&game->imgs.p, "./imgs/p_down.xpm", game);
	if (next == '0' || next == 'C' || next == 'X')
	{
		game->map[game->beginy][game->beginx] = '0';
		game->map[++game->beginy][game->beginx] = 'P';
		game->move++;
		if (next == 'C')
			game->collect--;
		if (game->collect == 0)
		{
			ft_change_imgs(game);
			if (next == 'X')
				game->enemy--;
		}
		else if (next == 'X')
			return (ft_game_over(game));
	}
	else if (next == 'E' && game->collect == 0)
		return (ft_game_win(game));
	mlx_clear_window(game->imgs.mlx, game->imgs.window);
	ft_print_game(game);
	return (0);
}

int	ft_move_right(t_game *game)
{
	char	next;

	next = game->map[game->beginy][game->beginx + 1];
	ft_mlx_xpm_file_to_img(&game->imgs.p, "./imgs/p_right.xpm", game);
	if (next == '0' || next == 'C' || next == 'X')
	{
		game->map[game->beginy][game->beginx] = '0';
		game->map[game->beginy][++game->beginx] = 'P';
		game->move++;
		if (next == 'C')
			game->collect--;
		if (game->collect == 0)
		{
			ft_change_imgs(game);
			if (next == 'X')
				game->enemy--;
		}
		else if (next == 'X')
			return (ft_game_over(game));
	}
	else if (next == 'E' && game->collect == 0)
		return (ft_game_win(game));
	mlx_clear_window(game->imgs.mlx, game->imgs.window);
	ft_print_game(game);
	return (0);
}

int	ft_move_left(t_game *game)
{
	char	next;

	next = game->map[game->beginy][game->beginx - 1];
	ft_mlx_xpm_file_to_img(&game->imgs.p, "./imgs/p_left.xpm", game);
	if (next == '0' || next == 'C' || next == 'X')
	{
		game->map[game->beginy][game->beginx] = '0';
		game->map[game->beginy][--game->beginx] = 'P';
		game->move++;
		if (next == 'C')
			game->collect--;
		if (game->collect == 0)
		{
			ft_change_imgs(game);
			if (next == 'X')
				game->enemy--;
		}
		else if (next == 'X')
			return (ft_game_over(game));
	}
	else if (next == 'E' && game->collect == 0)
		return (ft_game_win(game));
	mlx_clear_window(game->imgs.mlx, game->imgs.window);
	ft_print_game(game);
	return (0);
}
