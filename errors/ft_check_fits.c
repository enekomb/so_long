/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_check_fits.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emunoz <emunoz@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/03/15 15:17:30 by emunoz            #+#    #+#             */
/*   Updated: 2023/10/05 17:26:26 by emunoz           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../so_long.h"


static int	ft_check_fits2(t_game *game)
{
	int	i;

	i = 0;
	while (game->buff[i])
	{
		if (game->buff[i] == '\n' && game->buff[i + 1] == '\n')
			return (1);
		i++;
	}
	return (0);
}


int	ft_check_fits(t_game *game)
{
	int	i;

	if (ft_check_fits2(game) == 1)
		return (0);
	i = ft_strlen(game->buff);
	if (game->buff[i - 1] != '1')
		i = 0;
	game->map = ft_split(game->buff, '\n', game);
	if (!game->map)
		i = 0;
	game->map2 = ft_split(game->buff, '\n', game);
	free(game->buff);
	return (i);
}
