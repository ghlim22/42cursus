/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_base_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/06/22 19:35:33 by gylim             #+#    #+#             */
/*   Updated: 2023/06/26 17:36:24 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "deque.h"
#include "push_swap.h"
#include "stack.h"

static int	_sort_case1(int arr[3], t_deque a)
{
	if (arr[1] > arr[2])
	{
		if (rra(a) == -1 || sa(a) == -1)
			return (-1);
	}
	return (0);
}

static int	_sort_case2(int arr[3], t_deque a)
{
	if (arr[1] < arr[2])
		return (ra(a));
	if (sa(a) == -1 || rra(a) == -1)
		return (-1);
	return (0);
}

static int	_sort_case3(int arr[3], t_deque a)
{
	if (arr[1] < arr[2])
		return (sa(a));
	return (rra(a));
}

int	sort_cases(int arr[3], t_deque a)
{
	if (arr[0] < arr[1] && arr[0] < arr[2])
		return (_sort_case1(arr, a));
	if (arr[0] > arr[1] && arr[0] > arr[2])
		return (_sort_case2(arr, a));
	return (_sort_case3(arr, a));
}
