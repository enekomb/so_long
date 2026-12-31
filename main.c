/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emunoz <emunoz@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/15 10:15:40 by emunoz            #+#    #+#             */
/*   Updated: 2026/12/30 15:00:00 by emunoz           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"
#include "mlx_linux/mlx.h"
#include <stdlib.h>
#include <unistd.h>

#define EVENT_CLOSE 17
#define NO_EVENT_MASK 0

static int	fail(t_game *game, const char *message)
{
	ft_putstr_fd("Error\n", STDERR_FILENO);
	ft_putstr_fd(message, STDERR_FILENO);
	ft_putstr_fd("\n", STDERR_FILENO);
	free_game(game);
	return (EXIT_FAILURE);
}

int	main(int argc, char **argv)
{
	t_game		game;
	const char	*problem;

	game = (t_game){0};
	if (argc != 2)
		return (fail(&game, "Usage: ./so_long maps/small.ber"));
	problem = load_map(argv[1], &game.map);
	if (problem)
		return (fail(&game, problem));
	if (!place_enemies(&game))
		return (fail(&game, "There is not enough memory"));
	if (!open_window(&game))
		return (fail(&game, "The window or its pictures cannot be opened"));
	draw_board(&game);
	draw_move_count(&game);
	mlx_key_hook(game.window, handle_key, &game);
	mlx_hook(game.window, EVENT_CLOSE, NO_EVENT_MASK, close_game, &game);
	mlx_loop_hook(game.mlx, update_enemies, &game);
	mlx_loop(game.mlx);
	return (EXIT_SUCCESS);
}
