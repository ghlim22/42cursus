/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/05/27 11:03:35 by gylim             #+#    #+#             */
/*   Updated: 2023/06/19 15:28:15 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include <unistd.h>
#include "libft.h"
#include "mlx.h"
#include "so_long.h"

static void	run(t_map *map)
{
	render_background(map);
	mlx_hook(map->win, ON_DESTROY, 0, exit_program2, (void *)map);
	mlx_key_hook(map->win, move, (void *)map);
	mlx_loop_hook(map->mlx, render, (void *)map);
	mlx_loop(map->mlx);
}

int	main(int argc, char **argv)
{
	t_map	*map;

	map = (t_map *)ft_calloc(1, sizeof(t_map));
	if (map == NULL)
		exit_with_perr();
	if (argc != 2)
	{
		free(map);
		ft_printf(STDOUT_FILENO, "so_long: usage: ./so_long map_file(.ber)\n");
		return (0);
	}
	if (open_map(argv[1], map) == -1)
	{
		ft_printf(STDOUT_FILENO, "Error\ninvalid map or file open error.\n");
		free(map);
		return (0);
	}
	if (build_map(map) == -1)
	{
		ft_printf(STDOUT_FILENO, "Error\nmap build error.\n");
		destroy_arr(map->arr, 0);
		free(map);
	}
	run(map);
	return (0);
}
