/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_rotate_bonus.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/06/27 09:10:46 by gylim             #+#    #+#             */
/*   Updated: 2023/06/27 11:35:36 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "deque_bonus.h"
#include "stack_bonus.h"

static int	_rotate(t_deque dq)
{
	int	top_item;

	if (dq_size(dq) <= 1)
		return (0);
	top_item = dq_front(dq);
	if (dq_delete_front(dq) == -1)
		return (-1);
	return (dq_add_rear(dq, top_item));
}

int	ra(t_deque a)
{
	return (_rotate(a));
}

int	rb(t_deque b)
{
	return (_rotate(b));
}

int	rr(t_deque a, t_deque b)
{
	if (_rotate(a) == -1)
		return (-1);
	return (_rotate(b));
}
