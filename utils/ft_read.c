/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_read.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emunoz <emunoz@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/15 10:01:28 by emunoz            #+#    #+#             */
/*   Updated: 2023/02/21 11:29:22 by emunoz           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../so_long.h"

char	*ft_read(int fd, char *buff, char *tmp)
{
	char	*aux;
	int		bytes;

	bytes = 1;
	while (bytes != 0)
	{
		bytes = read(fd, buff, BUFFER_SIZE);
		if (bytes == -1)
			return (0);
		else if (bytes == 0)
			break ;
		buff[bytes] = '\0';
		if (!tmp)
			tmp = ft_strdup("");
		aux = tmp;
		tmp = ft_strjoin(aux, buff);
	}
	return (tmp);
}
