/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_open.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/06/04 14:25:01 by gylim             #+#    #+#             */
/*   Updated: 2023/06/19 15:03:21 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>
#include "libft.h"
#include "so_long.h"

int	check_elements(t_map *map);
int	check_ability(const t_map *map);

static int	is_valid_file_path(char *path)
{
	int	len;

	if (path == NULL)
		return (-1);
	len = ft_strlen(path);
	if (len < 4)
		return (-1);
	if (path[len - 4] != '.' || path[len - 3] != 'b' || \
		path[len - 2] != 'e' || path[len - 1] != 'r')
		return (-1);
	return (0);
}

/*
return NULL on failure.
The caller must handle the case which return value is an empty string("").
*/
static char	*read_map_line(int fd)
{
	char	*map;
	char	*line;

	map = ft_strdup("");
	if (map == NULL)
		return (NULL);
	while (1)
	{
		line = get_next_line(fd);
		if (line == NULL)
			break ;
		if (append(&map, line) == 0)
		{
			free(line);
			free(map);
			return (NULL);
		}
		free(line);
		line = NULL;
	}
	return (map);
}

static int	check_linefeed(char *line)
{
	int	i;

	i = 0;
	while (line[i] != '\0')
	{
		if (line[i] == '\n' && line[i + 1] == '\n')
			return (-1);
		++i;
	}
	return (0);
}

static int	get_map_line(char *path, char **map_line)
{
	int		fd;
	char	*line;

	if (is_valid_file_path(path) == -1)
		return (-1);
	fd = open(path, O_RDONLY);
	if (fd == -1)
		return (-1);
	line = read_map_line(fd);
	if (line == NULL)
	{
		close(fd);
		return (-1);
	}
	if (*line == '\0' || check_linefeed(line) == -1)
	{
		free(line);
		close(fd);
		return (-1);
	}
	*map_line = line;
	close(fd);
	return (0);
}

/*
map->arr will be deallocated on failure.
*/
int	open_map(char *path, t_map *map)
{
	char	*map_line;

	map_line = NULL;
	if (get_map_line(path, &map_line) == -1)
		return (-1);
	map->arr = ft_split(map_line, '\n');
	if (map->arr == NULL)
	{
		if (map_line != NULL)
			free(map_line);
		return (-1);
	}
	if (check_elements(map) == -1 || check_ability(map) == -1)
		return (destroy_arr_str(map->arr, map_line, -1));
	free(map_line);
	return (0);
}
