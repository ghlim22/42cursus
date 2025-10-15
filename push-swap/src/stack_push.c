/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_push.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/06/22 19:17:02 by gylim             #+#    #+#             */
/*   Updated: 2023/06/26 17:50:15 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include "deque.h"
#include "stack.h"

static int	_push(t_deque dst, t_deque src)
{
	int	src_top_item;

	if (dq_empty(src))
		return (0);
	src_top_item = dq_front(src);
	if (dq_delete_front(src) == -1)
		return (-1);
	return (dq_add_front(dst, src_top_item));
}

int	pa(t_deque a, t_deque b)
{
	if (write(STDOUT_FILENO, "pa\n", 3) == -1)
		return (-1);
	return (_push(a, b));
}

int	pb(t_deque a, t_deque b)
{
	if (write(STDOUT_FILENO, "pb\n", 3) == -1)
		return (-1);
	return (_push(b, a));
}
