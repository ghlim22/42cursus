/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_btoa.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/06/23 10:36:24 by gylim             #+#    #+#             */
/*   Updated: 2023/06/26 17:37:34 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include "deque.h"
#include "push_swap.h"
#include "stack.h"

static int	_btoa_cmp(int cur, int key, t_ll var)
{
	return (cur > key && get_abs(cur - key) < var);
}

static int	_btoa_compute(t_deque a, t_data *data)
{
	get_info(a, data);
	if (data->item < data->stack_min || data->item > data->stack_max)
	{
		data->loc = data->stack_min_loc;
		if (rotate(a, data, 0) == -1)
			return (-1);
	}
	else
	{
		data->loc = find_nearest(a, data->item, _btoa_cmp);
		if (rotate(a, data, 0) == -1)
			return (-1);
	}
	move_inst(data);
	return (0);
}

static int	_btoa_push(t_deque a, t_deque b)
{
	t_data	data;

	init_data(&data);
	data.loc = 0;
	data.item = dq_front(b);
	if (_btoa_compute(a, &data) == -1)
		return (-1);
	if (run_insts(a, b, &data) == -1 || pa(a, b) == -1)
		return (-1);
	return (0);
}

int	btoa(t_deque a, t_deque b)
{
	if (a == NULL || b == NULL)
		return (-1);
	while (!dq_empty(b))
	{
		if (_btoa_push(a, b) == -1)
			return (-1);
	}
	return (0);
}
