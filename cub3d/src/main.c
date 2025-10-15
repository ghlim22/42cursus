/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/01/08 19:24:18 by gylim             #+#    #+#             */
/*   Updated: 2024/01/12 19:15:14 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"
#include "libft.h"
#include "mlx.h"
#include <stdio.h>

#define DEBUG 1

int	main(int ac, char *av[])
{
	t_cub	*cub;

	cub = new_cub();
	if (!map_parser(cub, ac, av))
	{
		fprintf(stderr, "ERROR\n");
		return (0);
	}
#ifdef DEBUG
	/* print player's information and the map */
	printf("pos_x: %f, pos_y: %f\n", cub->player->pos_x, cub->player->pos_y);
	printf("dir_x: %f, dir_y: %f\n", cub->player->dir_x, cub->player->dir_y);
	printf("\n");

	printf("Ceiling color info: %08x\n", cub->t_info->c_trgb);
	printf("Floor color info: %08x\n", cub->t_info->f_trgb);

	// printf("ceiling color info: ");
	// for (int i = 0; i < 3; ++i)
	// 	printf("%d ", cub->t_info->ceiling_rgb[i]);
	// printf("\nfloor color info: ");
	// for (int i = 0; i < 3; ++i)
	// 	printf("%d ", cub->t_info->floor_rgb[i]);
	printf("\n\n");
	for (int i = 0; i < cub->map->height; ++i)
	{
		for (int j = 0; j < cub->map->width; ++j)
			printf("%d", (int)(cub->map->data[i][j]));
		printf("\n");
	}
#endif
	return (0);
}
