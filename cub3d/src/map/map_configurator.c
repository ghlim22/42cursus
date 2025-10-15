#include "cub.h"
#include "map.h"

int	mcf_tinfo_checker(t_cub *cub)
{
	int	fd;
	int	i;

	i = 0;
	while (i < 4)
	{
		fd = open(cub->t_info->texture_paths[i], O_RDONLY);
		if (fd == -1)
			return (0);
		close(fd);
		++i;
	}
	return (1);
}

int	map_configurator(t_cub *c, char *path)
{
	int	fd;

	fd = open(path, O_RDONLY);
	if (fd == -1)
		return (0);
	if (!mcf_set_data(c, fd) || !mcf_checker(c))
		return (mcf_clean(fd, 0));
	if (!mcf_tinfo_checker(c))
		return (mcf_clean(fd, 0));
	if (!mcf_cinfo_checker(c))
		return (mcf_clean(fd, 0));
	return (mcf_clean(fd, 1));
}
