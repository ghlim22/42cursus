#include "cub.h"
#include "map.h"

static int	mc_component_checker(const char *s, int *pos)
{
	while (*s)
	{
		if (!mc_check_set(*s, MAP_ELEMENT_SET))
			return (0);
		if (mc_check_set(*s, PLAYER_POSITION_SET))
			++*pos;
		if (*pos > 1)
			return (0);
		++s;
	}
	return (1);
}

static char	*mc_skip_blank_lines(t_cub *c, int fd)
{
	char	*line;

	while (1)
	{
		line = get_next_line(fd);
		if (line == NULL)
			break ;
		if (!mc_is_blank(line))
			break ;
		free(line);
		++c->skip;
	}
	return (line);
}

/* for a non-blank line */
static int	mc_line_checker(char *line, int arr[])
{
	int	len;

	if (arr[3] > 0)
		return (0);
	if (!mc_component_checker(line, arr + 2))
		return (0);
	len = ft_strlen(line) - mc_has_eol(line);
	if (len > arr[1])
		arr[1] = len;
	++arr[0];
	return (1);
}

/* arr <- 0: height, 1: width, 2: pos count, 3: empty line cnt*/
int	mc_get_size(t_cub *c, int fd)
{
	char		*line;
	static int	arr[4];

	line = mc_skip_blank_lines(c, fd);
	if (line == NULL)
		return (0);
	while (line != NULL)
	{
		if (mc_is_blank(line))
			++arr[3];
		else if (!mc_line_checker(line, arr))
			break ;
		free(line);
		line = get_next_line(fd);
	}
	if (line != NULL || arr[2] != 1)
	{
		free(line);
		return (0);
	}
	c->map->height = arr[0];
	c->map->width = arr[1];
	return (1);
}
