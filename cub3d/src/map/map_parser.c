#include "cub.h"
#include "map.h"

int	map_parser(t_cub *cub, int ac, char *av[])
{
	if (cub == NULL)
		return (0);
	if (!args_checker(ac, av))
	{
		printf("Error\nargs_checker error\n");
		return (0);
	}
	if (!map_checker(cub, av[1]))
	{
		printf("Error\nmap_checker error\n");
		return (0);
	}
	if (!map_configurator(cub, av[1]))
	{
		printf("Error\nmap configurator error\n");
		return (0);
	}
	return (1);
}
