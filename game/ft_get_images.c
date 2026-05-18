/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_get_images.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emunoz <emunoz@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/21 11:00:19 by emunoz            #+#    #+#             */
/*   Updated: 2023/03/08 10:59:37 by emunoz           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../so_long.h"

void	ft_mlx_xpm_file_to_img(void	**ptr, char *dir, t_game *game)
{
	int	res;

	res = 32;
	*ptr = mlx_xpm_file_to_image(game->imgs.mlx, dir, &res, &res);
	if (!*ptr)
	{
		write(1, "Image_Error\n", 13);
		exit(1);
	}
}

void	ft_get_images(t_game *game)
{
	ft_mlx_xpm_file_to_img(&game->imgs.b, "./imgs/back.xpm", game);
	ft_mlx_xpm_file_to_img(&game->imgs.c, "./imgs/colect.xpm", game);
	ft_mlx_xpm_file_to_img(&game->imgs.e, "./imgs/exit_r.xpm", game);
	ft_mlx_xpm_file_to_img(&game->imgs.p, "./imgs/player.xpm", game);
	ft_mlx_xpm_file_to_img(&game->imgs.w, "./imgs/wall.xpm", game);
	ft_mlx_xpm_file_to_img(&game->imgs.x, "./imgs/enemy.xpm", game);
	ft_mlx_xpm_file_to_img(&game->imgs.win, "./imgs/game_win.xpm", game);
	ft_mlx_xpm_file_to_img(&game->imgs.over, "./imgs/game_over.xpm", game);
}
