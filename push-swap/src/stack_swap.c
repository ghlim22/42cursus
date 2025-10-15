/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_swap.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/06/22 19:18:17 by gylim             #+#    #+#             */
/*   Updated: 2023/06/26 17:48:50 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include "deque.h"
#include "stack.h"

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
	if (write(STDOUT_FILENO, "sa\n", 3) == -1)
		return (-1);
	return (_swap(a));
}

int	sb(t_deque b)
{
	if (write(STDOUT_FILENO, "sb\n", 3) == -1)
		return (-1);
	return (_swap(b));
}

int	ss(t_deque a, t_deque b)
{	
	if (write(STDOUT_FILENO, "ss\n", 3) == -1)
		return (-1);
	if (_swap(a) == -1 || _swap(b) == -1)
		return (-1);
	return (0);
}
