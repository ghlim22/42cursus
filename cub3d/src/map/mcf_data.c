#include "cub.h"
#include "map.h"

static int	mcf_skip(t_cub *c, int fd)
{
	char	*line;
	int		i;

	i = 0;
	while (i < c->skip)
	{
		line = get_next_line(fd);
		if (line == NULL)
			return (0);
		free(line);
		++i;
	}
	return (1);
}

/*
 * pos_x: row #
 * pos_y: col #
 */
static int	mcf_is_player(t_cub *cub, char ch, int r, int c)
{
	double	x;
	double	y;

	if (!(ch == 'N' || ch == 'W' || ch == 'E' || ch == 'S'))
		return (0);
	x = 0.0;
	y = 0.0;
	cub->player->pos_x = r;
	cub->player->pos_y = c;
	if (ch == 'N')
		x = -1.0;
	else if (ch == 'S')
		x = 1.0;
	else if (ch == 'W')
		y = -1.0;
	else
		y = 1.0;
	cub->player->dir_x = x;
	cub->player->dir_y = y;
	return (1);
}

static void	mcf_fill_row(t_cub *c, const char *line, int row)
{
	int	i;
	int	len;
	int	ch;

	len = ft_strlen(line) - mc_has_eol(line);
	i = 0;
	while (i < len)
	{
		if (line[i] == '0')
			ch = 0;
		else if (line[i] == '1')
			ch = 1;
		else if (mcf_is_player(c, line[i], row, i))
			ch = 0; 
		else
			ch = 2;
		c->map->data[row][i] = ch;
		++i;
	}
	while (i < c->map->width)
	{
		c->map->data[row][i] = 2;
		++i;
	}
}

static int	mcf_fill_data(t_cub *c, int fd)
{
	int		r;
	char	*line;

	r = 0;
	while (r < c->map->height)
	{
		line = get_next_line(fd);
		if (line == NULL)
			return (0);
		mcf_fill_row(c, line, r);
		++r;
	}
	return (1);
}

int	mcf_set_data(t_cub *c, int fd)
{
	c->map->data = mcf_alloc(c->map->height, c->map->width);
	if (c->map->data == NULL || !mcf_skip(c, fd) || !mcf_fill_data(c, fd))
		return (0);
	return (1);
}
