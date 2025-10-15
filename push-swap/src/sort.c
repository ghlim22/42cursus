/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/06/22 19:23:49 by gylim             #+#    #+#             */
/*   Updated: 2023/06/27 18:36:41 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include "deque.h"
#include "push_swap.h"
#include "stack.h"

int	sort_base(t_deque a);

static int	_error_return(t_deque b)
{
	dq_destroy(b);
	return (-1);
}

static int	_destroy_return(t_deque b)
{
	dq_destroy(b);
	return (0);
}

int	sort(t_deque a)
{
	t_deque	b;

	b = dq_new();
	if (b == NULL)
		return (-1);
	if (dq_size(a) <= 3)
	{
		if (sort_base(a) == -1)
			return (_error_return(b));
		return (_destroy_return(b));
	}
	if (pb(a, b) == -1 || pb(a, b) == -1)
		return (_error_return(b));
	if (atob(a, b) == -1)
		return (_error_return(b));
	if (sort_base(a) == -1)
		return (_error_return(b));
	if (btoa(a, b) == -1)
		return (_error_return(b));
	if (rearrange(a) == -1)
		return (_error_return(b));
	return (_destroy_return(b));
}
