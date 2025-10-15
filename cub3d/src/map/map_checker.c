#include "cub.h"
#include "map.h"

static int	mc_read_tinfo(t_cub *c, int fd)
{
	int			cnt;
	static int	id_cnt[6];
	char		*line;

	cnt = 0;
	while (cnt < 6)
	{
		line = get_next_line(fd);
		if (line == NULL)
			break ;
		if (!mc_is_blank(line) && !mc_tchecker(c, line, id_cnt, &cnt))
		{
			free(line);
			break ;
		}
		free(line);
		++c->skip;
	}
	if (cnt < 6)
		return (0);
	return (1);
}

static int	mc_read(t_cub *c, int fd)
{
	if (!mc_read_tinfo(c, fd))
		return (0);
	if (!mc_get_size(c, fd))
		return (0);
	return (1);
}

int	map_checker(t_cub *c, char *path)
{
	int	fd;

	fd = open(path, O_RDONLY);
	if (fd == -1)
		return (0);
	if (!mc_read(c, fd))
		return (mc_clean(fd, 0));
	return (mc_clean(fd, 1));
}
