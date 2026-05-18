/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emunoz <emunoz@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/15 10:15:40 by emunoz            #+#    #+#             */
/*   Updated: 2023/10/06 20:56:16 by emunoz           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

char	*ft_get_map(t_game *game)
{
	char	*tmp;

	game->fd = open(game->file, O_RDONLY);
	if (game->fd < 0 || BUFFER_SIZE <= 0)
		return (0);
	game->buff = (char *)malloc((BUFFER_SIZE + 1) * sizeof(char));
	if (!game->buff)
		return (0);
	tmp = "";
	game->buff = ft_read(game->fd, game->buff, tmp);
	close(game->fd);
	return (game->buff);
}

int	so_long(t_game *game)
{
	if (ft_check_ber(game) == 1)
	{
		write(1, "File_Error\n", 11);
		return (1);
	}
	else if (!ft_get_map(game))
	{
		write(1, "Open_Read_Error\n", 17);
		return (1);
	}
	else if (ft_check_fits(game) == 0)
	{
		write(1, "Map_Error\n", 11);
		return (1);
	}
	else if (ft_check_errors(game) != 0)
	{
		write(1, "Map_Error\n", 11);
		ft_free2(game->map, game);
		ft_free2(game->map2, game);
		return (1);
	}
	else
		ft_start_game(game);
	return (0);
}

int	main(int argc, char **argv)
{
	t_game	game;

	if (argc != 2)
		write(1, "Arg_Error\n", 11);
	else
	{
		game.file = argv[1];
		if (so_long(&game) == 1)
			return (0);
	}
	return (0);
}
