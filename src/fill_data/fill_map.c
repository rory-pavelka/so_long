#include "so_long.h"

void	fill_map_tiles(t_data *data)
{
	int	i;
	int	j;

	i = 0;
	while (i < data->map->height)
	{
		j = 0;
		while (j < data->map->width)
		{
			if (data->map->map[i][j] == '1')
				mlx_put_image_to_window(
					data->mlx_ptr, data->win_ptr, data->textures[1],
					j * TILE_SIZE, i * TILE_SIZE);
			else if (data->map->map[i][j] == '0' || data->map->map[i][j] == 'P'
				|| data->map->map[i][j] == 'C' || data->map->map[i][j] == 'E')
				mlx_put_image_to_window(
					data->mlx_ptr, data->win_ptr, data->textures[0],
					j * TILE_SIZE, i * TILE_SIZE);
			j++;
		}
		i++;
	}
}

void	fill_map_entities(t_data *data)
{
	int	i;
	int	j;

	i = 0;
	while (i < data->map->height)
	{
		j = 0;
		while (j < data->map->width)
		{
			if (data->map->map[i][j] == 'P')
				mlx_put_image_to_window(
					data->mlx_ptr, data->win_ptr, data->textures[2],
					j * TILE_SIZE + OFFSET, i * TILE_SIZE + OFFSET);
			else if (data->map->map[i][j] == 'C')
				mlx_put_image_to_window(
					data->mlx_ptr, data->win_ptr, data->textures[3],
					j * TILE_SIZE + OFFSET, i * TILE_SIZE + OFFSET);
			else if (data->map->map[i][j] == 'E')
				mlx_put_image_to_window(
					data->mlx_ptr, data->win_ptr, data->textures[4],
					j * TILE_SIZE + OFFSET, i * TILE_SIZE + OFFSET);
			j++;
		}
		i++;
	}
}

void	fill_map(t_data *data)
{
	fill_map_tiles(data);
	fill_map_entities(data);
}
