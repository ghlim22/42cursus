/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_insts_bonus.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/06/27 10:32:45 by gylim             #+#    #+#             */
/*   Updated: 2023/06/27 18:28:16 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include "deque_bonus.h"
#include "push_swap_bonus.h"
#include "stack_bonus.h"

static int	_match(const char *s, char **arr)
{
	int		i;
	size_t	s_len;

	s_len = get_len(s);
	i = 0;
	if (s_len == 0)
		return (-1);
	while (i < INST_CNT)
	{
		if (ft_strncmp(s, arr[i], s_len) == 0 && s_len == get_len(arr[i]))
			return (i);
		i++;
	}
	return (-1);
}

static int	_execute(t_deque a, t_deque b, int inst_num)
{
	if (inst_num == RA)
		return (ra(a));
	else if (inst_num == RB)
		return (rb(b));
	else if (inst_num == RR)
		return (rr(a, b));
	else if (inst_num == RRA)
		return (rra(a));
	else if (inst_num == RRB)
		return (rrb(b));
	else if (inst_num == RRR)
		return (rrr(a, b));
	else if (inst_num == SA)
		return (sa(a));
	else if (inst_num == SB)
		return (sb(b));
	else if (inst_num == SS)
		return (ss(a, b));
	else if (inst_num == PA)
		return (pa(a, b));
	else if (inst_num == PB)
		return (pb(a, b));
	return (-1);
}

int	run_insts(t_deque a, t_deque b, char **arr)
{
	int		inst_num;
	char	*s;

	while (1)
	{
		s = get_next_line(0);
		if (s == NULL)
			break ;
		inst_num = _match(s, arr);
		if (inst_num == -1 || _execute(a, b, inst_num) == -1)
		{
			free(s);
			return (-1);
		}
		free(s);
	}
	return (0);
}
