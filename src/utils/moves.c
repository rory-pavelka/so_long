#include "so_long.h"

void	check_collectable_and_exit(t_data *data)
{
	if (data->map->map[data->map->start.x][data->map->start.y] == 'C')
	{
		data->map->collected++;
		data->map->map[data->map->start.x][data->map->start.y] = '0';
	}
	data->map->moves++;
	ft_printf("moves: %i, collected: %i out of %i\n",
		data->map->moves, data->map->collected, data->map->collectables);
	if (data->map->map[data->map->start.x][data->map->start.y] == 'E')
	{
		finish_exit(data);
	}
}

void	move_up(t_data *data)
{
	if (data->map->map[data->map->start.x - 1][data->map->start.y] != '1'
		&& (data->map->collected == data->map->collectables
		|| data->map->map[data->map->start.x - 1][data->map->start.y] != 'E'))
	{
		mlx_put_image_to_window(
			data->mlx_ptr, data->win_ptr, data->textures[0],
			data->map->start.y * TILE_SIZE, data->map->start.x * TILE_SIZE);
		data->map->start.x -= 1;
		mlx_put_image_to_window(
			data->mlx_ptr, data->win_ptr, data->textures[2],
			data->map->start.y * TILE_SIZE + OFFSET,
			data->map->start.x * TILE_SIZE + OFFSET);
		check_collectable_and_exit(data);
	}
}

void	move_left(t_data *data)
{
	if (data->map->map[data->map->start.x][data->map->start.y - 1] != '1'
		&& (data->map->collected == data->map->collectables
		|| data->map->map[data->map->start.x][data->map->start.y - 1] != 'E'))
	{
		mlx_put_image_to_window(
			data->mlx_ptr, data->win_ptr, data->textures[0],
			data->map->start.y * TILE_SIZE, data->map->start.x * TILE_SIZE);
		data->map->start.y -= 1;
		mlx_put_image_to_window(
			data->mlx_ptr, data->win_ptr, data->textures[2],
			data->map->start.y * TILE_SIZE + OFFSET,
			data->map->start.x * TILE_SIZE + OFFSET);
		check_collectable_and_exit(data);
	}
}

void	move_down(t_data *data)
{
	if (data->map->map[data->map->start.x + 1][data->map->start.y] != '1'
		&& (data->map->collected == data->map->collectables
		|| data->map->map[data->map->start.x + 1][data->map->start.y] != 'E'))
	{
		mlx_put_image_to_window(
			data->mlx_ptr, data->win_ptr, data->textures[0],
			data->map->start.y * TILE_SIZE, data->map->start.x * TILE_SIZE);
		data->map->start.x += 1;
		mlx_put_image_to_window(
			data->mlx_ptr, data->win_ptr, data->textures[2],
			data->map->start.y * TILE_SIZE + OFFSET,
			data->map->start.x * TILE_SIZE + OFFSET);
		check_collectable_and_exit(data);
	}
}

void	move_right(t_data *data)
{
	if (data->map->map[data->map->start.x][data->map->start.y + 1] != '1'
		&& (data->map->collected == data->map->collectables
		|| data->map->map[data->map->start.x][data->map->start.y + 1] != 'E'))
	{
		mlx_put_image_to_window(
			data->mlx_ptr, data->win_ptr, data->textures[0],
			data->map->start.y * TILE_SIZE, data->map->start.x * TILE_SIZE);
		data->map->start.y += 1;
		mlx_put_image_to_window(
			data->mlx_ptr, data->win_ptr, data->textures[2],
			data->map->start.y * TILE_SIZE + OFFSET,
			data->map->start.x * TILE_SIZE + OFFSET);
		check_collectable_and_exit(data);
	}
}
