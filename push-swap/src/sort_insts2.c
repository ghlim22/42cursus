/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_insts2.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/06/22 20:56:29 by gylim             #+#    #+#             */
/*   Updated: 2023/06/26 17:38:34 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include "stack.h"

int	get_inst_cnt(int inst[6])
{
	int	i;
	int	cnt;

	i = 0;
	cnt = 0;
	while (i < 6)
	{
		cnt += inst[i];
		i++;
	}
	return (cnt);
}

void	move_inst(t_data *data)
{
	int	i;

	i = 0;
	while (i < 6)
	{
		data->optimal_insts[i] = data->cur_insts[i];
		i++;
	}
}
