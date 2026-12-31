/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emunoz <emunoz@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/21 12:00:00 by emunoz            #+#    #+#             */
/*   Updated: 2026/12/30 15:00:00 by emunoz           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SO_LONG_H
# define SO_LONG_H

# include "libft/libft.h"
# include <stdbool.h>

# define SQUARE_SIZE 32

/* Characters of the map. */
# define FLOOR '0'
# define WALL '1'
# define COLLECTIBLE 'C'
# define ENEMY 'X'
# define EXIT 'E'
# define PLAYER 'P'

typedef enum e_image
{
	IMAGE_FLOOR,
	IMAGE_WALL,
	IMAGE_COLLECTIBLE,
	IMAGE_ENEMY,
	IMAGE_ENEMY_EDIBLE,
	IMAGE_EXIT_CLOSED,
	IMAGE_EXIT_OPEN,
	IMAGE_PLAYER_START,
	IMAGE_PLAYER_UP,
	IMAGE_PLAYER_DOWN,
	IMAGE_PLAYER_LEFT,
	IMAGE_PLAYER_RIGHT,
	IMAGE_VICTORY,
	IMAGE_DEFEAT,
	IMAGE_COUNT
}	t_image;

typedef struct s_position
{
	int	row;
	int	column;
}	t_position;

typedef struct s_map
{
	char		**rows;
	int			row_count;
	int			column_count;
	int			collectible_count;
	int			enemy_count;
	int			exit_count;
	int			player_count;
	t_position	player;
}	t_map;

/* column_step is 1 when it walks to the right and -1 to the left. */
typedef struct s_enemy
{
	t_position	position;
	int			column_step;
}	t_enemy;

typedef struct s_game
{
	t_map	map;
	t_enemy	*enemies;
	t_image	player_image;
	int		move_count;
	bool	has_started;
	bool	is_over;
	void	*mlx;
	void	*window;
	void	*images[IMAGE_COUNT];
}	t_game;

/* These functions return what is wrong with the map, or NULL. */
const char	*load_map(const char *path, t_map *map);
const char	*split_rows(const char *text, t_map *map);
const char	*check_shape(const t_map *map);
const char	*check_content(t_map *map);
const char	*check_paths(const t_map *map);

char		**copy_rows(const t_map *map);
void		free_rows(char **rows);

bool		open_window(t_game *game);
void		draw_board(const t_game *game);
void		draw_move_count(const t_game *game);
void		draw_ending(const t_game *game, t_image result);

bool		place_enemies(t_game *game);
void		remove_enemy(t_game *game, t_position position);
int			update_enemies(t_game *game);

int			handle_key(int key, t_game *game);
void		end_game(t_game *game, t_image result);
int			close_game(t_game *game);
void		free_game(t_game *game);

#endif
