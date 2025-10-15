/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/06/27 09:12:32 by gylim             #+#    #+#             */
/*   Updated: 2023/06/27 18:35:39 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include "deque_backend_bonus.h"
#include "push_swap_bonus.h"

int	get_abs(int val)
{
	if (val < 0)
		return (val * -1);
	return (val);
}

/* precondition: dq != NULL */
int	is_ascending(t_deque dq)
{
	struct s_node	*cur;

	cur = dq->front;
	while (cur)
	{
		if (cur->next != NULL && cur->item >= cur->next->item)
			return (0);
		cur = cur->next;
	}
	return (1);
}

void	print_error(void)
{
	write(STDERR_FILENO, "Error\n", 6);
}

void	print_ok(void)
{
	write(STDOUT_FILENO, "OK\n", 3);
}

void	print_ko(void)
{
	write(STDOUT_FILENO, "KO\n", 3);
}
