/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   load_map.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emunoz <emunoz@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/15 11:03:40 by emunoz            #+#    #+#             */
/*   Updated: 2026/12/30 15:00:00 by emunoz           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../so_long.h"
#include <stdlib.h>

#define EXTENSION ".ber"

static bool	has_map_extension(const char *path)
{
	const size_t	path_length = ft_strlen(path);
	const size_t	extension_length = ft_strlen(EXTENSION);

	return (path_length > extension_length
		&& !ft_strcmp(path + path_length - extension_length, EXTENSION));
}

const char	*load_map(const char *path, t_map *map)
{
	char		*text;
	const char	*problem;

	if (!has_map_extension(path))
		return ("The map has to be a .ber file");
	text = read_file(path);
	if (!text)
		return ("The map cannot be read");
	problem = split_rows(text, map);
	free(text);
	if (!problem)
		problem = check_shape(map);
	if (!problem)
		problem = check_content(map);
	if (!problem)
		problem = check_paths(map);
	return (problem);
}
