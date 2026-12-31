/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   memory.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emunoz <emunoz@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/15 10:05:24 by emunoz            #+#    #+#             */
/*   Updated: 2026/12/30 15:00:00 by emunoz           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include <stdlib.h>

void	*ft_memcpy(void *destination, const void *source, size_t size)
{
	unsigned char		*destination_bytes;
	const unsigned char	*source_bytes;

	destination_bytes = destination;
	source_bytes = source;
	while (size > 0)
	{
		size--;
		destination_bytes[size] = source_bytes[size];
	}
	return (destination);
}

/* Memory filled with zeros. */
void	*ft_calloc(size_t count, size_t size)
{
	unsigned char	*memory;
	size_t			index;

	memory = malloc(count * size);
	index = 0;
	while (memory && index < count * size)
		memory[index++] = 0;
	return (memory);
}

/* Copies the first characters of a text. */
char	*ft_strndup(const char *text, size_t length)
{
	char	*copy;

	copy = malloc(length + 1);
	if (!copy)
		return (NULL);
	ft_memcpy(copy, text, length);
	copy[length] = '\0';
	return (copy);
}
