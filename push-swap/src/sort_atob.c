/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_atob.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/06/22 19:45:06 by gylim             #+#    #+#             */
/*   Updated: 2023/06/26 17:35:38 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include "deque.h"
#include "deque_backend.h"
#include "push_swap.h"
#include "stack.h"

static int	_atob_cmp(int cur, int key, t_ll var)
{
	return (cur < key && get_abs(key - cur) < var);
}

static int	atob_compute(t_deque a, t_deque b, t_data *data)
{
	init_inst(data->cur_insts);
	if (rotate(a, data, 0) == -1)
		return (-1);
	if (data->item < data->stack_min || data->item > data->stack_max)
	{
		data->loc = data->stack_max_loc;
		if (rotate(b, data, 1) == -1)
			return (-1);
	}
	else
	{
		data->loc = find_nearest(b, data->item, _atob_cmp);
		if (rotate(b, data, 1) == -1)
			return (-1);
	}
	optimize_inst(data);
	return (0);
}

static int	_atob_push_init(t_deque a, t_deque b, t_data *data)
{
	init_data(data);
	if (get_info(b, data) == -1)
		return (-1);
	data->item = dq_front(a);
	data->loc = 0;
	if (atob_compute(a, b, data) == -1)
		return (-1);
	move_inst(data);
	return (0);
}

static int	_atob_push(t_deque a, t_deque b)
{
	int				i;
	t_data			data;
	struct s_node	*cur;

	if (_atob_push_init(a, b, &data) == -1)
		return (-1);
	cur = a->front->next;
	i = 1;
	while (cur != NULL)
	{
		data.item = cur->item;
		data.loc = i;
		if (atob_compute(a, b, &data) == -1)
			return (-1);
		i++;
		cur = cur->next;
	}
	if (run_insts(a, b, &data) == -1 || pb(a, b) == -1)
		return (-1);
	return (0);
}

int	atob(t_deque a, t_deque b)
{
	if (a == NULL || b == NULL)
		return (-1);
	while (dq_size(a) > 3)
	{
		if (_atob_push(a, b) == -1)
			return (-1);
	}
	return (0);
}
