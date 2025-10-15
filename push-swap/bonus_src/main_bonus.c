/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/06/27 08:45:57 by gylim             #+#    #+#             */
/*   Updated: 2023/06/27 16:41:37 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include <unistd.h>
#include "deque_bonus.h"
#include "push_swap_bonus.h"

static void	_error_exit(t_deque dq)
{
	dq_destroy(dq);
	print_error();
	exit(EXIT_SUCCESS);
}

static void	_destory_exit(t_deque dq)
{
	dq_destroy(dq);
	exit(EXIT_SUCCESS);
}

int	main(int ac, char **av)
{
	t_deque	a;

	if (ac < 2)
		return (0);
	a = dq_new();
	if (a == NULL || input(ac, av, a) == -1)
		_error_exit(a);
	if (sort(a) == -1)
		_error_exit(a);
	_destory_exit(a);
	return (0);
}
