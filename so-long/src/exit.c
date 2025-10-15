/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/05/29 21:15:46 by gylim             #+#    #+#             */
/*   Updated: 2023/06/19 14:18:44 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h> /* for perror() */
#include <stdlib.h> /* for exit(), free() */
#include "mlx.h"
#include "so_long.h"

void	exit_program(t_map *map, int exit_status)
{
	mlx_destroy_image(map->mlx, map->player.img.id);
	mlx_destroy_image(map->mlx, map->wall.id);
	mlx_destroy_image(map->mlx, map->col.img.id);
	mlx_destroy_image(map->mlx, map->floor.id);
	mlx_destroy_image(map->mlx, map->door.img.id);
	mlx_destroy_window(map->mlx, map->win);
	destroy_arr(map->arr, 0);
	map->win = NULL;
	map->mlx = NULL;
	free(map);
	exit(exit_status);
}

int	exit_program2(t_map *map)
{
	mlx_destroy_image(map->mlx, map->player.img.id);
	mlx_destroy_image(map->mlx, map->wall.id);
	mlx_destroy_image(map->mlx, map->col.img.id);
	mlx_destroy_image(map->mlx, map->floor.id);
	mlx_destroy_image(map->mlx, map->door.img.id);
	mlx_destroy_window(map->mlx, map->win);
	destroy_arr(map->arr, 0);
	map->win = NULL;
	map->mlx = NULL;
	free(map);
	exit(EXIT_SUCCESS);
	return (0);
}

void	exit_with_perr(void)
{
	perror("Error\nso_long");
	exit(EXIT_SUCCESS);
}
