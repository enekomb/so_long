/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_check_ber.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emunoz <emunoz@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/15 10:49:52 by emunoz            #+#    #+#             */
/*   Updated: 2023/02/23 12:02:30 by emunoz           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../so_long.h"

int	ft_check_ber(t_game *game)
{
	int	i;

	i = 0;
	if (!game->file)
		return (1);
	while (game->file[i] != '\0')
		i++;
	if (game->file[i - 1] != 'r' || game->file[i - 2] != 'e'
		|| game->file[i - 3] != 'b' || game->file[i - 4] != '.')
		return (1);
	return (0);
}
