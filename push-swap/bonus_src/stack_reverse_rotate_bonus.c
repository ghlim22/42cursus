/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_reverse_rotate_bonus.c                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/06/27 09:09:42 by gylim             #+#    #+#             */
/*   Updated: 2023/06/27 11:35:36 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "deque_bonus.h"
#include "stack_bonus.h"

static int	_r_rotate(t_deque dq)
{
	int	bottom_item;

	if (dq_size(dq) <= 1)
		return (0);
	bottom_item = dq_rear(dq);
	if (dq_delete_rear(dq) == -1)
		return (-1);
	return (dq_add_front(dq, bottom_item));
}

int	rra(t_deque a)
{
	return (_r_rotate(a));
}

int	rrb(t_deque b)
{
	return (_r_rotate(b));
}

int	rrr(t_deque a, t_deque b)
{
	if (_r_rotate(a) == -1)
		return (-1);
	return (_r_rotate(b));
}
