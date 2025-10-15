/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/06/22 18:13:47 by gylim             #+#    #+#             */
/*   Updated: 2023/06/26 21:02:17 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include "deque.h"
#include "push_swap.h"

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

int	main(int argc, char **argv)
{
	t_deque	a;

	if (argc < 2)
		return (0);
	a = dq_new();
	if (a == NULL || input(argc, argv, a) == -1)
		_error_exit(a);
	if (dq_size(a) <= 1 || is_ascending(a))
		_destory_exit(a);
	if (sort(a) == -1)
		_error_exit(a);
	dq_destroy(a);
	return (0);
}
