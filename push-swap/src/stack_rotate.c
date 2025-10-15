/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_rotate.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/06/22 19:20:09 by gylim             #+#    #+#             */
/*   Updated: 2023/06/26 17:48:05 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include "deque.h"
#include "stack.h"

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
	if (write(STDOUT_FILENO, "ra\n", 3) == -1)
		return (-1);
	return (_rotate(a));
}

int	rb(t_deque b)
{
	if (write(STDOUT_FILENO, "rb\n", 3) == -1)
		return (-1);
	return (_rotate(b));
}

int	rr(t_deque a, t_deque b)
{
	if (write(STDOUT_FILENO, "rr\n", 3) == -1)
		return (-1);
	if (_rotate(a) == -1)
		return (-1);
	return (_rotate(b));
}
