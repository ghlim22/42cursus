#include "libft.h"

static int	check_path(char *path)
{
	int	len;

	len = ft_strlen(path);
	if (len < 4)
		return (0);
	if (ft_strncmp(".cub", path + len - 4, 4) != 0)
		return (0);
	return (1);
}

int	args_checker(int ac, char *av[])
{
	if (ac != 2)
		return (0);
	if (!check_path(av[1]))
		return (0);
	return (1);
}
