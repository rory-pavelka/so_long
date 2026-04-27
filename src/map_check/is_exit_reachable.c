#include "so_long.h"

int	exit_recursive_part(char **map, int i, int j)
{
	if (map[i][j] == '1')
		return (0);
	if (map[i][j] == 'E')
		return (1);
	if (map[i][j] == '0'
		|| map[i][j] == 'C'
		|| map[i][j] == 'P')
	{
		map[i][j] = '*';
		if (exit_recursive_part(map, i + 1, j)
			|| exit_recursive_part(map, i - 1, j)
			|| exit_recursive_part(map, i, j + 1)
			|| exit_recursive_part(map, i, j - 1))
			return (1);
	}
	return (0);
}

void	is_exit_reachable(t_data *data, char *map_file)
{
	t_data	temp;

	temp.map = (t_map *)malloc(sizeof(t_map));
	if (!temp.map)
		exit_error(data, "Error\nmalloc() error");
	parse_map(map_file, &temp);
	if (!exit_recursive_part(
			temp.map->map, data->map->start.x, data->map->start.y))
	{
		free_map(&temp);
		free(temp.map);
		exit_error(data, "Error\nexit not reachable\n");
	}
	free_map(&temp);
	free(temp.map);
}
