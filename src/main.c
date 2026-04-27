#include "so_long.h"

int	on_destroy(t_data *data)
{
	exit_error(data, "");
	return (0);
}

long	get_time_ms(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return (tv.tv_sec * 1000 + tv.tv_usec / 1000);
}

int	on_keypress(int keycode, t_data *data)
{
	static long	last_move = 0;
	long		now;

	now = get_time_ms();
	if (now - last_move < 50)
		return (0);
	last_move = now;
	if (keycode == 65307)
		exit_error(data, "");
	if (keycode == 119 || keycode == 87)
		move_up(data);
	if (keycode == 97 || keycode == 65)
		move_left(data);
	if (keycode == 115 || keycode == 83)
		move_down(data);
	if (keycode == 100 || keycode == 68)
		move_right(data);
	return (0);
}

int	main(int argc, char **argv)
{
	t_data	data;

	arg_check(argc, argv[1]);
	fill_data(&data, argv[1]);
	map_check(&data, argv[1]);
	mlx_hook(data.win_ptr, KeyPress, KeyPressMask, &on_keypress, &data);
	mlx_hook(data.win_ptr, DestroyNotify, SNM, &on_destroy, &data);
	mlx_loop(data.mlx_ptr);
	finish_exit(&data);
}
