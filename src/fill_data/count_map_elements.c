#include "so_long.h"

void	count_collectables(t_data *data)
{
	int	i;
	int	j;

	i = 0;
	data->map->collectables = 0;
	while (i < data->map->height)
	{
		j = 0;
		while (j < data->map->width)
		{
			if (data->map->map[i][j] == 'C')
			{
				data->map->collectables++;
			}
			j++;
		}
		i++;
	}
	if (data->map->collectables == 0)
	{
		exit_error(data, "Error\nnot enough collectables\n");
	}
}

void	count_exits(t_data *data)
{
	int	i;
	int	j;
	int	exits;

	i = 0;
	exits = 0;
	while (i < data->map->height)
	{
		j = 0;
		while (j < data->map->width)
		{
			if (data->map->map[i][j] == 'E')
			{
				exits++;
			}
			j++;
		}
		i++;
	}
	if (exits != 1)
	{
		exit_error(data, "Error\nnot exatly one exit\n");
	}
}

void	count_players(t_data *data)
{
	int	i;
	int	j;
	int	players;

	i = 0;
	players = 0;
	while (i < data->map->height)
	{
		j = 0;
		while (j < data->map->width)
		{
			if (data->map->map[i][j] == 'P')
			{
				players++;
			}
			j++;
		}
		i++;
	}
	if (players != 1)
	{
		exit_error(data, "Error\nnot exactly one player\n");
	}
}
