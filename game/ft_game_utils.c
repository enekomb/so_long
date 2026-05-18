/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_game_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emunoz <emunoz@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/28 15:37:29 by emunoz            #+#    #+#             */
/*   Updated: 2023/07/06 17:21:57 by emunoz           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../so_long.h"

int	ft_screen(int keycode, t_game *game)
{
	if (keycode == 53 || keycode == 7)
		ft_end_game(game);
	return (0);
}

void	ft_putstr_mlx(t_game *game)
{
	int	i;
	int	c;
	int	j;
	int	a;

	c = 11101101;
	i = (game->rows + 1) * 31;
	j = (game->colums * 31);
	a = j / 2;
	mlx_string_put(game->imgs.mlx, game->imgs.window,
		a - 40, i, c, "Movements: ");
	mlx_string_put(game->imgs.mlx, game->imgs.window,
		a + 55, i, c, ft_itoa(game->move));
}

int	ft_game_over(t_game *game)
{
	int		i;
	int		j;
	int		c;
	int		a;
	char	*str;

	game->move++;
	i = (game->rows / 2) * 30;
	a = (game->rows + 1) * 25;
	j = (game->colums / 2) * 31;
	c = 11101101;
	str = "Press (ESC) or (X) to leave";
	mlx_clear_window(game->imgs.mlx, game->imgs.window);
	mlx_put_image_to_window(game->imgs.mlx, game->imgs.window,
		game->imgs.over, j, i);
	mlx_string_put(game->imgs.mlx, game->imgs.window, j - 40, a, c, str);
	mlx_key_hook(game->imgs.window, ft_screen, game);
	mlx_loop_hook(game->imgs.mlx, ft_game_over, game);
	return (1);
}

int	ft_game_win(t_game *game)
{
	int		i;
	int		j;
	int		c;
	int		a;
	char	*str;

	game->move++;
	i = (game->rows / 2) * 30;
	a = (game->rows + 1) * 25;
	j = (game->colums / 2) * 31;
	c = 11101101;
	str = "Press (ESC) or (X) to leave";
	mlx_clear_window(game->imgs.mlx, game->imgs.window);
	mlx_put_image_to_window(game->imgs.mlx, game->imgs.window,
		game->imgs.win, j, i);
	mlx_string_put(game->imgs.mlx, game->imgs.window, j - 40, a, c, str);
	mlx_key_hook(game->imgs.window, ft_screen, game);
	mlx_loop_hook(game->imgs.mlx, ft_game_win, game);
	return (0);
}
