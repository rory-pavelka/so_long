#include "so_long.h"

void	free_textures(t_data *data)
{
	int	i;

	i = 0;
	while (i < 5)
	{
		if (data->textures[i])
		{
			mlx_destroy_image(data->mlx_ptr, data->textures[i]);
			data->textures[i] = NULL;
		}
		i++;
	}
}

void	free_mlx_ptr(t_data *data)
{
	if (!data->mlx_ptr)
		return ;
	mlx_loop_end(data->mlx_ptr);
	if (data->win_ptr)
		mlx_destroy_window(data->mlx_ptr, data->win_ptr);
	mlx_destroy_display(data->mlx_ptr);
	free(data->mlx_ptr);
	data->mlx_ptr = NULL;
}

void	free_map(t_data *data)
{
	int	i;

	if (!data->map)
		return ;
	if (data->map->map)
	{
		i = 0;
		while (data->map->map[i])
			free(data->map->map[i++]);
		free(data->map->map);
	}
	free(data->map);
	data->map = NULL;
}

void	exit_error(t_data *data, char *message)
{
	if (data)
	{
		free_textures(data);
		free_mlx_ptr(data);
		free_map(data);
	}
	if (message[0])
		ft_putstr_fd(message, 2);
	exit(-1);
}

void	finish_exit(t_data *data)
{
	if (data->map->collected == data->map->collectables)
		ft_printf("Congratulations! You saved every mouse!\n");
	if (data)
	{
		free_textures(data);
		free_mlx_ptr(data);
		free_map(data);
	}
	exit(1);
}
