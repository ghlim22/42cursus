/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_push_bonus.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/06/27 09:08:53 by gylim             #+#    #+#             */
/*   Updated: 2023/06/27 11:35:36 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "deque_bonus.h"
#include "stack_bonus.h"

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
	return (_push(a, b));
}

int	pb(t_deque a, t_deque b)
{
	return (_push(b, a));
}
