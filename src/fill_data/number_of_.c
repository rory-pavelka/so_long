#include "so_long.h"

int	number_of_lines(char *str, t_data *data)
{
	int		fd;
	int		num_of_lines;
	char	*line;

	num_of_lines = 0;
	fd = open(str, O_RDONLY);
	if (fd < 0)
	{
		exit_error(data, "Error\nopen() error\n");
	}
	line = get_next_line(fd);
	if (line == NULL)
	{
		close(fd);
		return (0);
	}
	while (line != NULL)
	{
		num_of_lines++;
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
	return (num_of_lines);
}

int	number_of_columns(char *str, t_data *data)
{
	int		fd;
	int		num_of_columns;
	char	*line;

	num_of_columns = 0;
	fd = open(str, O_RDONLY);
	if (fd < 0)
	{
		exit_error(data, "Error\nopen() error\n");
	}
	line = get_next_line(fd);
	if (line == NULL)
	{
		close(fd);
		return (0);
	}
	num_of_columns = ft_strlen(line);
	while (line != NULL)
	{
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
	return (num_of_columns);
}
