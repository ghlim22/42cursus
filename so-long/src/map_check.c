/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_check.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/06/04 13:33:44 by gylim             #+#    #+#             */
/*   Updated: 2023/06/19 14:23:26 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include "libft.h"
#include "so_long.h"

static int	check_edges(t_map *map)
{
	int	x;
	int	y;

	y = 0;
	while (y < map->height)
	{
		if (y == 0 || y == map->height - 1)
		{
			x = 0;
			while (x < map->width)
			{
				if (map->arr[y][x] != '1')
					return (-1);
				x++;
			}
		}
		else
		{
			if (map->arr[y][0] != '1' || map->arr[y][map->width - 1] != '1')
				return (-1);
		}
		y++;
	}
	return (0);
}

static void	keep_location(t_map *map, char ch, int x, int y)
{
	if (ch == 'P')
	{
		map->player.cnt++;
		map->player.x = x;
		map->player.y = y;
	}
	else if (ch == 'E')
	{
		map->door.cnt++;
		map->door.x = x;
		map->door.y = y;
	}
}

static int	check_cnt(t_map *map)
{
	int	x;
	int	y;

	map->player.cnt = 0;
	map->door.cnt = 0;
	map->col.cnt = 0;
	y = -1;
	while (++y < map->height)
	{
		x = -1;
		while (++x < map->width)
		{
			if (map->arr[y][x] == 'P')
				keep_location(map, 'P', x, y);
			else if (map->arr[y][x] == 'E')
				keep_location(map, 'E', x, y);
			else if (map->arr[y][x] == 'C')
				map->col.cnt++;
			else if (map->arr[y][x] != '1' && map->arr[y][x] != '0')
				return (0);
		}
	}
	return (map->player.cnt == 1 && map->door.cnt == 1 && map->col.cnt >= 1);
}

static int	get_size(t_map *map)
{
	int	height;
	int	width;

	if (map->arr == NULL)
		return (-1);
	width = ft_strlen(map->arr[0]);
	height = 1;
	while (map->arr[height] != NULL)
	{
		if (ft_strlen(map->arr[height]) != (size_t)width)
			return (-1);
		height++;
	}
	map->height = height;
	map->width = width;
	return (0);
}

int	check_elements(t_map *map)
{
	if (get_size(map) == -1)
		return (-1);
	if (map->height < 3 || map->width < 3)
		return (-1);
	if (check_edges(map) == -1 || !check_cnt(map))
		return (-1);
	return (0);
}
