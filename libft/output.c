/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   output.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emunoz <emunoz@student.42urduliz.com>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/27 12:45:35 by emunoz            #+#    #+#             */
/*   Updated: 2026/12/30 15:00:00 by emunoz           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include <unistd.h>

void	ft_putstr_fd(const char *text, int file_descriptor)
{
	if (write(file_descriptor, text, ft_strlen(text)) < 0)
		return ;
}

/* Writes a positive number backwards from `end` and returns its start. */
char	*number_to_text(int number, char *end)
{
	*end = '\0';
	if (number == 0)
		*--end = '0';
	while (number > 0)
	{
		*--end = '0' + number % 10;
		number /= 10;
	}
	return (end);
}
