#pragma once

#include "../Libft/include/libft.h"
#include "../mlx/mlx.h"
#include <X11/X.h>
#include <X11/keysym.h>
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
#include <sys/time.h>

typedef struct s_coords
{
	int	x;
	int	y;
}	t_coords;

typedef struct s_map
{
	char		**map;
	int			width;
	int			height;
	t_coords	start;
	int			collected;
	int			collectables;
	int			moves;
}	t_map;

typedef struct s_data
{
	void	*mlx_ptr;
	void	*win_ptr;
	void	*textures[5];
	t_map	*map;
}	t_data;

# define FLOOR_PATH "./assets/floor.xpm"
# define WALL_PATH "./assets/wall.xpm"
# define PLAYER_PATH "./assets/player.xpm"
# define COLLECTABLE_PATH "./assets/collectable.xpm"
# define EXIT_PATH "./assets/exit.xpm"

# define TILE_SIZE 50
# define OFFSET 0

# define SNM StructureNotifyMask // shorter because it didn't fit one line

/* --- UTILS --- */

/* MOVES.C */

void	move_up(t_data *data);
void	move_left(t_data *data);
void	move_down(t_data *data);
void	move_right(t_data *data);
void	check_collectable_and_exit(t_data *data);

/* EXIT.C */

void	free_textures(t_data *data);
void	free_mlx_ptr(t_data *data);
void	free_map(t_data *data);
void	exit_error(t_data *data, char *message);
void	finish_exit(t_data *data);

/* ARG_CHECK.C */

char	*get_extension(const char *map_file);
void	arg_check(int argc, char *map_file);

/* --- MAP_CHECK --- */

void	map_check(t_data *data, char *map_file);
void	is_wall_intact(t_data *data);
void	is_map_only_valid_chars(t_data *data);
void	is_map_rectangle(t_data *data);
void	is_exit_reachable(t_data *data, char *map_file);
void	is_collectable_reachable(t_data *data, char *map_file);

/* --- FILL_DATA --- */

/* FILL_DATA.C */

void	load_textures(t_data *data);
void	parse_map(char *map_file, t_data *data);
void	find_starting_position(t_data *data);
void	fill_data(t_data *data, char *map_file);

/* COUNT_MAP_ELEMENTS.C */

void	count_collectables(t_data *data);
void	count_exits(t_data *data);
void	count_players(t_data *data);

/* FILL_MAP.C */

void	fill_map(t_data *data);

/* NUMBER_OF_.C */

int		number_of_lines(char *str, t_data *data);
int		number_of_columns(char *str, t_data *data);
