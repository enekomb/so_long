/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   read_file.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emunoz <emunoz@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/15 10:01:28 by emunoz            #+#    #+#             */
/*   Updated: 2026/12/30 15:00:00 by emunoz           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include <fcntl.h>
#include <stdlib.h>
#include <unistd.h>

#define CHUNK_SIZE 4096

/* Returns the text with the chunk added, and frees the old one. */
static char	*append(char *text, size_t length, const char *chunk, size_t size)
{
	char	*longer_text;

	longer_text = malloc(length + size + 1);
	if (longer_text)
	{
		ft_memcpy(longer_text, text, length);
		ft_memcpy(longer_text + length, chunk, size);
		longer_text[length + size] = '\0';
	}
	free(text);
	return (longer_text);
}

static char	*read_everything(int file_descriptor)
{
	char	chunk[CHUNK_SIZE];
	char	*text;
	size_t	length;
	ssize_t	size;

	text = ft_calloc(1, 1);
	length = 0;
	size = read(file_descriptor, chunk, CHUNK_SIZE);
	while (text && size > 0)
	{
		text = append(text, length, chunk, size);
		length += size;
		size = read(file_descriptor, chunk, CHUNK_SIZE);
	}
	if (size < 0)
	{
		free(text);
		return (NULL);
	}
	return (text);
}

/* Returns NULL if the file cannot be read. The caller frees the text. */
char	*read_file(const char *path)
{
	const int	file_descriptor = open(path, O_RDONLY);
	char		*text;

	if (file_descriptor < 0)
		return (NULL);
	text = read_everything(file_descriptor);
	close(file_descriptor);
	return (text);
}
