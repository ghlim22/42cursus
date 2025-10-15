/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_reverse_rotate.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/06/22 19:21:41 by gylim             #+#    #+#             */
/*   Updated: 2023/06/26 17:47:40 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include "deque.h"
#include "stack.h"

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
	if (write(STDOUT_FILENO, "rra\n", 4) == -1)
		return (-1);
	return (_r_rotate(a));
}

int	rrb(t_deque b)
{
	if (write(STDOUT_FILENO, "rrb\n", 4) == -1)
		return (-1);
	return (_r_rotate(b));
}

int	rrr(t_deque a, t_deque b)
{
	if (write(STDOUT_FILENO, "rrr\n", 4) == -1)
		return (-1);
	if (_r_rotate(a) == -1)
		return (-1);
	return (_r_rotate(b));
}
