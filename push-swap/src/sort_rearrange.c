/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_rearrange.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/06/23 10:58:54 by gylim             #+#    #+#             */
/*   Updated: 2023/06/26 17:39:03 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include "deque.h"
#include "push_swap.h"
#include "stack.h"

int	rearrange(t_deque a)
{
	t_data	data;

	init_data(&data);
	get_info(a, &data);
	data.loc = data.stack_min_loc;
	if (rotate(a, &data, 0) == -1)
		return (-1);
	move_inst(&data);
	if (run_insts(a, NULL, &data) == -1)
		return (-1);
	return (0);
}
