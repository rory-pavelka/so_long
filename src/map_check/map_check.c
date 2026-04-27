#include "so_long.h"

void	is_wall_intact(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->map->width)
	{
		if (data->map->map[0][i] != '1'
			|| data->map->map[data->map->height - 1][i] != '1')
		{
			exit_error(data, "Error\nwall not intact\n");
		}
		i++;
	}
	i = 0;
	while (i < data->map->height)
	{
		if (data->map->map[i][0] != '1'
			|| data->map->map[i][data->map->width - 1] != '1')
		{
			exit_error(data, "Error\nwall not intact\n");
		}
		i++;
	}
}

void	is_map_only_valid_chars(t_data *data)
{
	int	i;
	int	j;

	i = 0;
	while (i < data->map->height)
	{
		j = 0;
		while (j < data->map->width)
		{
			if (data->map->map[i][j] != '0'
				&& data->map->map[i][j] != '1'
				&& data->map->map[i][j] != 'P'
				&& data->map->map[i][j] != 'C'
				&& data->map->map[i][j] != 'E')
			{
				exit_error(data, "Error\nillegal character in map\n");
			}
			j++;
		}
		i++;
	}
}

void	is_map_rectangle(t_data *data)
{
	int	i;
	int	len;

	len = ft_strlen(data->map->map[0]);
	i = 1;
	while (i < data->map->height)
	{
		if (ft_strlen(data->map->map[i]) != len)
		{
			exit_error(data, "Error\nmap not rectangular\n");
		}
		i++;
	}
}

void	map_check(t_data *data, char *map_file)
{
	is_wall_intact(data);
	is_map_rectangle(data);
	is_map_only_valid_chars(data);
	is_exit_reachable(data, map_file);
	is_collectable_reachable(data, map_file);
}
