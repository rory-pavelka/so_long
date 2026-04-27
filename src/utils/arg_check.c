#include "so_long.h"

char	*get_extension(const char *map_file)
{
	char	*dot;

	dot = ft_strrchr(map_file, '.');
	if (!dot || dot == map_file || dot[-1] == '/')
		return ("");
	return (dot + 1);
}

void	arg_check(int argc, char *map_file)
{
	char	*extension;

	if (argc != 2)
	{
		ft_putstr_fd("Error\nnot exactly 2 arguments!\n", 2);
		exit(-1);
	}
	extension = get_extension(map_file);
	if (ft_strncmp(extension, "ber", 4) != 0)
	{
		ft_putstr_fd("Error\nmap_file is not .ber\n", 2);
		exit(-1);
	}
}
