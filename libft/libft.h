/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   libft.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emunoz <emunoz@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/21 12:00:00 by emunoz            #+#    #+#             */
/*   Updated: 2026/12/30 15:00:00 by emunoz           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef LIBFT_H
# define LIBFT_H

# include <stddef.h>

/* 42 does not allow the standard library: ft_ is our own version of it. */
size_t	ft_strlen(const char *text);
int		ft_strcmp(const char *first, const char *second);
char	*ft_strchr(const char *text, char character);
size_t	ft_strspn(const char *text, const char *accepted);
size_t	ft_strcspn(const char *text, const char *rejected);

void	*ft_memcpy(void *destination, const void *source, size_t size);
void	*ft_calloc(size_t count, size_t size);
char	*ft_strndup(const char *text, size_t length);

void	ft_putstr_fd(const char *text, int file_descriptor);
char	*number_to_text(int number, char *end);
char	*read_file(const char *path);

#endif
