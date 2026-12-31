/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   strings.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emunoz <emunoz@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/15 10:05:21 by emunoz            #+#    #+#             */
/*   Updated: 2026/12/30 15:00:00 by emunoz           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

size_t	ft_strlen(const char *text)
{
	size_t	length;

	length = 0;
	while (text[length])
		length++;
	return (length);
}

int	ft_strcmp(const char *first, const char *second)
{
	while (*first && *first == *second)
	{
		first++;
		second++;
	}
	return ((unsigned char)*first - (unsigned char)*second);
}

char	*ft_strchr(const char *text, char character)
{
	while (*text && *text != character)
		text++;
	if (*text != character)
		return (NULL);
	return ((char *)text);
}

/* Length of the start of the text that only has those characters. */
size_t	ft_strspn(const char *text, const char *accepted)
{
	size_t	length;

	length = 0;
	while (text[length] && ft_strchr(accepted, text[length]))
		length++;
	return (length);
}

/* Length of the start of the text that has none of those characters. */
size_t	ft_strcspn(const char *text, const char *rejected)
{
	size_t	length;

	length = 0;
	while (text[length] && !ft_strchr(rejected, text[length]))
		length++;
	return (length);
}
