/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_base.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/06/22 19:29:09 by gylim             #+#    #+#             */
/*   Updated: 2023/06/26 17:36:49 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include "deque.h"
#include "deque_backend.h"
#include "push_swap.h"
#include "stack.h"

int	sort_cases(int arr[3], t_deque a);

static int	_get_three(t_deque dq, int arr[3])
{
	if (dq == NULL || dq_size(dq) != 3)
		return (-1);
	arr[0] = dq->front->item;
	arr[1] = dq->front->next->item;
	arr[2] = dq->rear->item;
	return (0);
}

/* precondition: stk_a's size <= 3 */
int	sort_base(t_deque a)
{
	int	arr[3];

	if (dq_size(a) <= 1)
		return (0);
	if (dq_size(a) == 2)
	{
		if (!is_ascending(a))
			ra(a);
		return (0);
	}
	if (_get_three(a, arr) == -1)
		return (-1);
	return (sort_cases(arr, a));
}
