/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_start_game.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emunoz < emunoz@student.42urduliz.com >    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/21 12:37:03 by emunoz            #+#    #+#             */
/*   Updated: 2025/05/14 16:26:08 by emunoz           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../so_long.h"

void	ft_change_imgs(t_game *game)
{
	ft_mlx_xpm_file_to_img(&game->imgs.e, "./imgs/exit_g.xpm", game);
	ft_mlx_xpm_file_to_img(&game->imgs.x, "./imgs/enemy_eat.xpm", game);
}

int	ft_close(t_game *game)
{
	ft_end_game(game);
	return (0);
}

int	ft_key_hook(int keycode, t_game *game)
{
	if (keycode == 65307)
		ft_end_game(game);
	if (keycode)
		mlx_loop_hook(game->imgs.mlx, ft_loops, game);
	if (keycode == 65362)
		ft_move_up(game);
	if (keycode == 65364)
		ft_move_down(game);
	if (keycode == 65363)
		ft_move_right(game);
	if (keycode == 65361)
		ft_move_left(game);
	ft_putstr_mlx(game);
	return (0);
}

void	ft_start_game(t_game *game)
{
	int	i;
	int	j;

	game->move = 0;
	i = (game->rows + 1) * 32;
	j = game->colums * 32;
	game->imgs.mlx = mlx_init();
	game->imgs.window = mlx_new_window(game->imgs.mlx, j, i, "so_long");
	ft_get_images(game);
	ft_print_game(game);
	ft_putstr_mlx(game);
	ft_flag_maker(game);
	mlx_key_hook(game->imgs.window, ft_key_hook, game);
	mlx_hook(game->imgs.window, 17, 17, ft_close, game);
	mlx_loop(game->imgs.mlx);
}
