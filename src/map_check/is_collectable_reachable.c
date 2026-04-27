#include "so_long.h"

void	coll_recursive_part(char **map, int i, int j, int *collectable_count)
{
	if (map[i][j] == '1' || map[i][j] == 'E')
		return ;
	if (map[i][j] == 'C')
		(*collectable_count)++;
	if (map[i][j] == '0'
		|| map[i][j] == 'C'
		|| map[i][j] == 'P')
	{
		map[i][j] = '*';
		coll_recursive_part(map, i + 1, j, collectable_count);
		coll_recursive_part(map, i - 1, j, collectable_count);
		coll_recursive_part(map, i, j + 1, collectable_count);
		coll_recursive_part(map, i, j - 1, collectable_count);
	}
}

void	is_collectable_reachable(t_data *data, char *map_file)
{
	t_data	temp;
	int		collectable_count;

	collectable_count = 0;
	temp.map = (t_map *)malloc(sizeof(t_map));
	if (!temp.map)
		exit_error(data, "Error\nmalloc() error");
	parse_map(map_file, &temp);
	coll_recursive_part(temp.map->map, data->map->start.x, data->map->start.y,
		&collectable_count);
	if (collectable_count != data->map->collectables)
	{
		free_map(&temp);
		free(temp.map);
		exit_error(data, "Error\nnot every collectable reachable\n");
	}
	free_map(&temp);
	free(temp.map);
}
