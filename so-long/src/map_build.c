/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_build.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/06/04 16:42:53 by gylim             #+#    #+#             */
/*   Updated: 2023/06/15 17:41:57 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include "mlx.h"
#include "so_long.h"

static int	build_error_handler(t_map *map, void **arr, int size)
{
	int	i;

	i = 0;
	while (i < size)
	{
		mlx_destroy_image(map->mlx, arr[i]);
		i++;
	}
	mlx_destroy_window(map->mlx, map->win);
	free(map->mlx);
	return (-1);
}

static void	take_img(t_map *map, void **arr)
{
	map->player.img.id = arr[0];
	map->wall.id = arr[1];
	map->floor.id = arr[2];
	map->door.img.id = arr[3];
	map->col.img.id = arr[4];
}

static int	convert_img(t_map *map)
{
	void	*arr[5];

	arr[0] = mlx_xpm_file_to_image(map->mlx, "./img/togepi.xpm", \
	&map->player.img.width, &map->player.img.height);
	if (arr[0] == NULL)
		return (build_error_handler(map, arr, 0));
	arr[1] = mlx_xpm_file_to_image(map->mlx, "./img/wall.xpm", \
	&map->wall.width, &map->wall.height);
	if (arr[1] == NULL)
		return (build_error_handler(map, arr, 1));
	arr[2] = mlx_xpm_file_to_image(map->mlx, "./img/road.xpm", \
	&map->floor.width, &map->floor.height);
	if (arr[2] == NULL)
		return (build_error_handler(map, arr, 2));
	arr[3] = mlx_xpm_file_to_image(map->mlx, "./img/box.xpm", \
	&map->door.img.width, &map->door.img.height);
	if (arr[3] == NULL)
		return (build_error_handler(map, arr, 3));
	arr[4] = mlx_xpm_file_to_image(map->mlx, "./img/key.xpm", \
	&map->col.img.width, &map->col.img.height);
	if (arr[4] == NULL)
		return (build_error_handler(map, arr, 4));
	take_img(map, arr);
	return (0);
}

int	build_map(t_map *map)
{
	map->mv = 0;
	map->mlx = mlx_init();
	if (map->mlx == NULL)
		return (-1);
	map->win = mlx_new_window(map->mlx, map->width * UNIT_SIZE, \
	map->height * UNIT_SIZE, PROGRAM_NAME);
	if (map->win == NULL)
	{
		free(map->mlx);
		return (-1);
	}
	if (convert_img(map) == -1)
		return (-1);
	return (0);
}
