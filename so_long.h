/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emunoz < emunoz@student.42urduliz.com >    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/10 12:14:57 by emunoz            #+#    #+#             */
/*   Updated: 2025/05/14 16:14:44 by emunoz           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SO_LONG_H
# define SO_LONG_H

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif

# include <fcntl.h>
# include <unistd.h>
# include <stdlib.h>
# include <stdio.h>

# include "mlx_linux/mlx.h"

typedef struct s_enemy
{
	int	x;
	int	y;
}	t_enemy;

typedef struct s_imgs
{
	void	*mlx;
	void	*window;
	void	*b;
	void	*p;
	void	*c;
	void	*e;
	void	*w;
	void	*x;
	void	*win;
	void	*over;
}	t_imgs;

typedef struct s_game
{
	char	*file;
	int		fd;
	char	*buff;
	char	**map;
	char	**map2;
	int		colums;
	int		rows;
	int		player;
	int		beginx;
	int		beginy;
	int		exit;
	int		collect;
	int		enemy;
	int		move;
	int		*flag;
	t_imgs	imgs;
	t_enemy	*enemys;
}	t_game;

// errors
int		ft_check_errors(t_game *game);
int		ft_check_ber(t_game *game);;
int		ft_check_rectangle(t_game *game);
int		ft_check_fits(t_game *game);
int		ft_check_walls(t_game *game);
int		ft_check_content(t_game *game);
int		ft_check_exit(t_game *game);

// utils
char	**ft_split(char const *s, char c, t_game *game);
char	*ft_read(int fd, char *buff, char *tmp);
char	*ft_strjoin(char const *s1, char const *s2);
char	*ft_substr(char const *s, unsigned int start, size_t len);
char	*ft_strdup(const char *s);
char	*ft_strchr(const char *s, int c);
size_t	ft_strlen(const char *str);
char	*ft_itoa(int n);

// game utils
void	ft_putstr_mlx(t_game *game);
int		ft_end_game(t_game *game);
int		ft_game_over(t_game *game);
int		ft_game_win(t_game *game);
void	ft_change_imgs(t_game *game);
void	ft_free2(char **tab, t_game *game);
void	ft_flag_maker(t_game *game);

// print
void	ft_start_game(t_game *game);
void	ft_print_game(t_game *game);
void	ft_get_images(t_game *game);

// hooks
int		ft_key_hook(int keycode, t_game *game);
int		ft_screen(int keycode, t_game *game);
int		ft_loops(t_game *game);

// movements
int		ft_move_up(t_game *game);
int		ft_move_down(t_game *game);
int		ft_move_right(t_game *game);
int		ft_move_left(t_game *game);
void	ft_enemy_pos(t_game *game, t_enemy *enemy);

// core
int		so_long(t_game *game);
char	*ft_get_map(t_game *game);
void	ft_mlx_xpm_file_to_img(void	**ptr, char *dir, t_game *game);

#endif