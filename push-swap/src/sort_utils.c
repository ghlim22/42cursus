/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/06/22 19:50:41 by gylim             #+#    #+#             */
/*   Updated: 2023/06/26 17:52:22 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include "deque.h"
#include "deque_backend.h"
#include "push_swap.h"

static void	_get_info_init(t_deque dq, t_data *data)
{
	data->stack_max = dq_front(dq);
	data->stack_min = dq_front(dq);
	data->stack_max_loc = 0;
	data->stack_min_loc = 0;
}

int	get_info(t_deque dq, t_data *data)
{
	int				i;
	struct s_node	*cur;

	if (dq == NULL || data == NULL || dq_empty(dq))
		return (-1);
	_get_info_init(dq, data);
	i = 1;
	cur = dq->front->next;
	while (cur != NULL)
	{
		if (cur->item < data->stack_min)
		{
			data->stack_min = cur->item;
			data->stack_min_loc = i;
		}
		if (cur->item > data->stack_max)
		{
			data->stack_max = cur->item;
			data->stack_max_loc = i;
		}
		i++;
		cur = cur->next;
	}	
	return (0);
}

void	init_data(t_data *data)
{
	data->stack_max = 0;
	data->stack_min = 0;
	data->stack_max_loc = 0;
	data->stack_min_loc = 0;
	data->item = 0;
	data->loc = 0;
	init_inst(data->cur_insts);
	init_inst(data->optimal_insts);
}

/* flag: 0 if dq is stack 'a', 1 if stack 'b' */
int	rotate(t_deque dq, t_data *data, int flag)
{
	int	loc;

	loc = data->loc;
	if (loc < 0 || loc >= dq_size(dq))
		return (-1);
	if (loc == 0)
		return (0);
	if (loc < (dq_size(dq) + 1) / 2)
	{
		if (flag == 0)
			data->cur_insts[RA] = loc;
		else
			data->cur_insts[RB] = loc;
	}
	else
	{
		if (flag == 0)
			data->cur_insts[RRA] = dq_size(dq) - loc;
		else
			data->cur_insts[RRB] = dq_size(dq) - loc;
	}
	return (0);
}
