/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strdup.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emunoz <emunoz@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/15 10:05:24 by emunoz            #+#    #+#             */
/*   Updated: 2023/02/16 11:44:51 by emunoz           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../so_long.h"

char	*ft_strdup(const char *s)
{
	int		i;
	int		j;
	char	*str1;

	if (s != NULL)
	{
		i = ft_strlen(s);
		j = 0;
		str1 = (char *)malloc(i + 1 * sizeof(char));
		if (!str1)
			return (0);
		while (i > j)
		{
			str1[j] = s[j];
			j++;
		}
		str1[j] = '\0';
		return (str1);
	}
	return (0);
}
