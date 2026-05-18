/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_check_errors.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emunoz <emunoz@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/15 11:03:40 by emunoz            #+#    #+#             */
/*   Updated: 2023/04/20 17:31:56 by emunoz           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../so_long.h"

int	ft_check_errors(t_game *game)
{
	game->player = 0;
	if (ft_check_rectangle(game) == 1)
		return (1);
	if (ft_check_walls(game) == 1)
		return (2);
	if (ft_check_content(game) == 1)
		return (3);
	if (game->player != 1)
		return (4);
	if (game->exit <= 0)
		return (5);
	if (game->collect <= 0)
		return (6);
	if (ft_check_exit(game) == 1)
		return (7);
	return (0);
}
