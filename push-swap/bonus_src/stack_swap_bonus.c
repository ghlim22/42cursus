/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_swap_bonus.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/06/27 09:11:24 by gylim             #+#    #+#             */
/*   Updated: 2023/06/27 11:35:36 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "deque_bonus.h"
#include "stack_bonus.h"

/* swap the first 2 elements at the front of the deque. */
static int	_swap(t_deque dq)
{
	int	top_item;
	int	second_item;

	if (dq_size(dq) > 1)
	{
		top_item = dq_front(dq);
		dq_delete_front(dq);
		second_item = dq_front(dq);
		dq_delete_front(dq);
		if (dq_add_front(dq, top_item) == -1)
			return (-1);
		if (dq_add_front(dq, second_item) == -1)
			return (-1);
	}
	return (0);
}

int	sa(t_deque a)
{
	return (_swap(a));
}

int	sb(t_deque b)
{
	return (_swap(b));
}

int	ss(t_deque a, t_deque b)
{	
	if (_swap(a) == -1 || _swap(b) == -1)
		return (-1);
	return (0);
}
