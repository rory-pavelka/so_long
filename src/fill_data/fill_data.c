#include "so_long.h"

void	load_textures(t_data *data)
{
	int	size;
	int	i;

	size = TILE_SIZE;
	data->textures[0] = mlx_xpm_file_to_image(
			data->mlx_ptr, FLOOR_PATH, &size, &size);
	data->textures[1] = mlx_xpm_file_to_image(
			data->mlx_ptr, WALL_PATH, &size, &size);
	data->textures[2] = mlx_xpm_file_to_image(
			data->mlx_ptr, PLAYER_PATH, &size, &size);
	data->textures[3] = mlx_xpm_file_to_image(
			data->mlx_ptr, COLLECTABLE_PATH, &size, &size);
	data->textures[4] = mlx_xpm_file_to_image(
			data->mlx_ptr, EXIT_PATH, &size, &size);
	i = 0;
	while (i < 5)
	{
		if (!data->textures[i++])
			exit_error(data, "Error\ntextures not loaded\n");
	}
}

void	newline_check(t_data *data, char **long_str)
{
	int	i;

	if ((*long_str)[ft_strlen(*long_str) - 1] == '\n')
	{
		free(*long_str);
		exit_error(data, "Error\nmap file invalid (newline at the end)\n");
	}
	i = 0;
	while ((*long_str)[i])
	{
		if ((*long_str)[i] == '\n' && (*long_str)[i + 1] == '\n')
		{
			free(*long_str);
			exit_error(data, "Error\nmap file invalid (newline inside)\n");
		}
		i++;
	}
}

void	parse_map(char *map_file, t_data *data)
{
	int		fd;
	char	*long_str;

	data->map->height = number_of_lines(map_file, data);
	data->map->width = number_of_columns(map_file, data) - 1;
	if (data->map->height <= 0 || data->map->width <= 0)
		exit_error(data, "Error\nheight or width <= 0\n");
	fd = open(map_file, O_RDONLY);
	if (fd < 0)
		exit_error(data, "Error\nopen() error\n");
	long_str = get_whole_file(fd);
	close(fd);
	if (long_str[ft_strlen(long_str) - 1] == '\n')
		long_str[ft_strlen(long_str) - 1] = '\0';
	newline_check(data, &long_str);
	data->map->map = ft_split(long_str, '\n');
	free(long_str);
	if (!data->map->map)
		exit_error(data, "Error\nmap not created\n");
}

void	find_starting_position(t_data *data)
{
	int	i;
	int	j;

	data->map->start.x = -1;
	data->map->start.y = -1;
	i = 0;
	while (i < data->map->height)
	{
		j = 0;
		while (j < data->map->width)
		{
			if (data->map->map[i][j] == 'P')
			{
				data->map->start.x = i;
				data->map->start.y = j;
			}
			j++;
		}
		i++;
	}
	if (data->map->start.x == -1 && data->map->start.y == -1)
		exit_error(data, "Error\nstarting position not found\n");
}

void	fill_data(t_data *data, char *map_file)
{
	data->mlx_ptr = mlx_init();
	if (!data->mlx_ptr)
		exit_error(data, "Error\nmlx_init() error\n");
	data->win_ptr = NULL;
	data->map = (t_map *)malloc(sizeof(t_map));
	data->map->map = NULL;
	load_textures(data);
	parse_map(map_file, data);
	count_collectables(data);
	count_exits(data);
	count_players(data);
	find_starting_position(data);
	data->win_ptr = mlx_new_window(data->mlx_ptr,
			data->map->width * TILE_SIZE,
			data->map->height * TILE_SIZE, "so_long");
	if (!data->win_ptr)
		exit_error(data, "Error\nmlx_new_window() error\n");
	fill_map(data);
	data->map->moves = 0;
	data->map->collected = 0;
}
