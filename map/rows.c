/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rows.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emunoz <emunoz@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/15 10:06:45 by emunoz            #+#    #+#             */
/*   Updated: 2026/12/30 15:00:00 by emunoz           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../so_long.h"
#include <stdlib.h>

static int	count_rows(const char *text)
{
	int	count;

	count = 0;
	while (*text)
	{
		count++;
		text += ft_strcspn(text, "\n");
		if (*text == '\n')
			text++;
	}
	return (count);
}

/* An empty line, even at the start, is not a valid row. */
const char	*split_rows(const char *text, t_map *map)
{
	size_t	length;

	map->column_count = ft_strcspn(text, "\n");
	map->rows = ft_calloc(count_rows(text) + 1, sizeof(char *));
	if (!map->rows)
		return ("There is not enough memory");
	while (*text)
	{
		length = ft_strcspn(text, "\n");
		if (length == 0)
			return ("The map has an empty line");
		map->rows[map->row_count] = ft_strndup(text, length);
		if (!map->rows[map->row_count])
			return ("There is not enough memory");
		map->row_count++;
		text += length;
		if (*text == '\n')
			text++;
	}
	return (NULL);
}

char	**copy_rows(const t_map *map)
{
	char	**copy;
	int		row;

	copy = ft_calloc(map->row_count + 1, sizeof(char *));
	row = 0;
	while (copy && row < map->row_count)
	{
		copy[row] = ft_strndup(map->rows[row], map->column_count);
		if (!copy[row])
		{
			free_rows(copy);
			return (NULL);
		}
		row++;
	}
	return (copy);
}

void	free_rows(char **rows)
{
	int	row;

	row = 0;
	while (rows && rows[row])
		free(rows[row++]);
	free(rows);
}
