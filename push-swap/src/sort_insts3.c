/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_insts3.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/06/22 21:07:58 by gylim             #+#    #+#             */
/*   Updated: 2023/06/26 21:10:37 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include "stack.h"

static int	_run(t_deque a, t_deque b, int inst_idx)
{
	int	ret;

	if (inst_idx == RA)
		ret = ra(a);
	else if (inst_idx == RB)
		ret = rb(b);
	else if (inst_idx == RR)
		ret = rr(a, b);
	else if (inst_idx == RRA)
		ret = rra(a);
	else if (inst_idx == RRB)
		ret = rrb(b);
	else
		ret = rrr(a, b);
	return (ret);
}

int	run_insts(t_deque a, t_deque b, t_data *data)
{
	int	i;
	int	j;

	i = 0;
	while (i < 6)
	{
		j = 0;
		while (j < data->optimal_insts[i])
		{
			if (_run(a, b, i) == -1)
				return (-1);
			j++;
		}
		i++;
	}
	return (0);
}
