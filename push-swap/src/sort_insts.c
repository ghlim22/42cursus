/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_insts.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/06/22 20:25:29 by gylim             #+#    #+#             */
/*   Updated: 2023/06/26 17:38:18 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	init_inst(int inst[6])
{
	int	i;

	i = 0;
	while (i < 6)
	{
		inst[i] = 0;
		i++;
	}
}

static void	_opt_1(int inst[6])
{
	if (inst[RA] < inst[RB])
	{
		inst[RR] = inst[RA];
		inst[RB] -= inst[RA];
		inst[RA] = 0;
	}
	else
	{
		inst[RR] = inst[RB];
		inst[RA] -= inst[RB];
		inst[RB] = 0;
	}
}

static void	_opt_2(int inst[6])
{
	if (inst[RRA] < inst[RRB])
	{
		inst[RRR] = inst[RRA];
		inst[RRB] -= inst[RRA];
		inst[RRA] = 0;
	}
	else
	{
		inst[RRR] = inst[RRB];
		inst[RRA] -= inst[RRB];
		inst[RRB] = 0;
	}
}

void	optimize_inst(t_data *data)
{
	_opt_1(data->cur_insts);
	_opt_2(data->cur_insts);
	if (get_inst_cnt(data->cur_insts) < get_inst_cnt(data->optimal_insts))
		move_inst(data);
}
