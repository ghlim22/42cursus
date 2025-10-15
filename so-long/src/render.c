/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/06/04 17:39:12 by gylim             #+#    #+#             */
/*   Updated: 2023/06/15 21:36:28 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include "mlx.h"
#include "libft.h"
#include "so_long.h"

static void	put_img(t_map *map, void *img_ptr, int x, int y)
{
	x *= UNIT_SIZE;
	y *= UNIT_SIZE;
	mlx_put_image_to_window(map->mlx, map->win, img_ptr, x, y);
}

void	render_background(t_map *map)
{
	int	x;
	int	y;

	y = -1;
	while (++y < map->height)
	{
		x = -1;
		while (++x < map->width)
		{
			if (map->arr[y][x] == '1')
				put_img(map, map->wall.id, x, y);
			else
			{
				put_img(map, map->floor.id, x, y);
				if (map->arr[y][x] == 'C')
					put_img(map, map->col.img.id, x, y);
				if (map->arr[y][x] == 'E')
					put_img(map, map->door.img.id, x, y);
			}
		}
	}
}

static void	check_stat(t_map *map)
{
	int	x;
	int	y;

	x = map->player.x;
	y = map->player.y;
	put_img(map, map->player.img.id, x, y);
	if (map->arr[y][x] == 'C')
	{
		map->col.cnt--;
		map->arr[y][x] = '0';
	}
	if (map->arr[y][x] == 'E')
	{
		if (map->col.cnt == 0)
		{
			ft_printf(1, "success!\n");
			exit_program(map, EXIT_SUCCESS);
		}
	}
}

int	render(t_map *map)
{	
	static int	x;
	static int	y;

	if (x != map->player.x || y != map->player.y)
	{
		if (x != 0 || y != 0)
		{
			if (x == map->door.x && y == map->door.y)
			{
				put_img(map, map->floor.id, x, y);
				put_img(map, map->door.img.id, x, y);
			}
			else
				put_img(map, map->floor.id, x, y);
		}
		x = map->player.x;
		y = map->player.y;
		check_stat(map);
	}
	return (0);
}
