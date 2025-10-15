/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   move.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/05/29 21:29:02 by gylim             #+#    #+#             */
/*   Updated: 2023/06/15 21:36:28 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include "libft.h"
#include "so_long.h"

static int	move_up(t_map *map)
{
	int	x;
	int	y;

	x = map->player.x;
	y = map->player.y;
	if (y > 0 && map->arr[y - 1][x] != '1')
	{
		map->player.y--;
		return (1);
	}
	return (0);
}

static int	move_down(t_map *map)
{
	int	x;
	int	y;

	x = map->player.x;
	y = map->player.y;
	if (y < map->height - 1 && map->arr[y + 1][x] != '1')
	{
		map->player.y++;
		return (1);
	}
	return (0);
}

static int	move_left(t_map *map)
{
	int	x;
	int	y;

	x = map->player.x;
	y = map->player.y;
	if (x > 0 && map->arr[y][x - 1] != '1')
	{
		map->player.x--;
		return (1);
	}
	return (0);
}

static int	move_right(t_map *map)
{
	int	x;
	int	y;

	x = map->player.x;
	y = map->player.y;
	if (x < map->width - 1 && map->arr[y][x + 1] != '1')
	{
		map->player.x++;
		return (1);
	}
	return (0);
}

int	move(int keycode, t_map *map)
{
	int	moved;

	moved = 0;
	if (keycode == KEY_ESC)
	{
		ft_printf(1, "exit!\n");
		exit_program(map, EXIT_SUCCESS);
	}
	else if (keycode == KEY_W)
		moved = move_up(map);
	else if (keycode == KEY_S)
		moved = move_down(map);
	else if (keycode == KEY_D)
		moved = move_right(map);
	else if (keycode == KEY_A)
		moved = move_left(map);
	if (moved == 1)
	{
		map->mv++;
		ft_printf(1, "movements #: %d\n", map->mv);
	}
	return (0);
}
