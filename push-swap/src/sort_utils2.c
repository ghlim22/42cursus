/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_utils2.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/06/22 20:23:16 by gylim             #+#    #+#             */
/*   Updated: 2023/06/26 17:41:35 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <limits.h>
#include <stdlib.h>
#include "deque.h"
#include "deque_backend.h"
#include "push_swap.h"

int	find_nearest(t_deque dq, int key, int (*cmp)(int, int, t_ll))
{
	int				i;
	int				loc;
	t_ll			var;
	struct s_node	*cur;

	var = LLONG_MAX;
	i = 0;
	cur = dq->front;
	while (cur != NULL)
	{
		if (cmp(cur->item, key, var))
		{
			loc = i;
			var = get_abs(cur->item - key);
		}
		i++;
		cur = cur->next;
	}
	return (loc);
}
