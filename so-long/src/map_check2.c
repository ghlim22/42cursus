/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_check2.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/06/04 14:37:03 by gylim             #+#    #+#             */
/*   Updated: 2023/06/15 18:04:49 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include "libft.h"
#include "so_long.h"

static char	**alloc_vis(const t_map *map)
{
	int		i;
	char	**vis;

	vis = (char **)ft_calloc(map->height + 1, sizeof(char *));
	if (vis == NULL)
		return (NULL);
	i = 0;
	while (i < map->height)
	{
		vis[i] = (char *)ft_calloc(map->width, sizeof(char));
		if (vis[i] == NULL)
		{
			destroy_arr(vis, 0);
			return (NULL);
		}
		i++;
	}
	vis[i] = NULL;
	return (vis);
}

static void	visit(t_map *map, char **vis, int x, int y)
{
	vis[y][x] = 1;
	if ('E' == map->arr[y][x])
		(map->exit_cnt)++;
	else if ('C' == map->arr[y][x])
		(map->col_cnt)++;
	if (y > 0 && map->arr[y - 1][x] != '1' && vis[y - 1][x] == 0)
		visit(map, vis, x, y - 1);
	if (y < map->height - 1 && map->arr[y + 1][x] != '1' && vis[y + 1][x] == 0)
		visit(map, vis, x, y + 1);
	if (x > 0 && map->arr[y][x - 1] != '1' && vis[y][x - 1] == 0)
		visit(map, vis, x - 1, y);
	if (x < map->width - 1 && map->arr[y][x + 1] != '1' && vis[y][x + 1] == 0)
		visit(map, vis, x + 1, y);
}

int	check_ability(t_map *map)
{
	char	**vis;

	map->exit_cnt = 0;
	map->col_cnt = 0;
	vis = alloc_vis(map);
	if (vis == NULL)
		return (-1);
	visit(map, vis, map->player.x, map->player.y);
	if (map->exit_cnt == map->door.cnt && map->col_cnt == map->col.cnt)
		return (destroy_arr(vis, 0));
	else
		return (destroy_arr(vis, -1));
}
