/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/06/27 10:08:26 by gylim             #+#    #+#             */
/*   Updated: 2023/06/27 16:25:13 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include "deque_bonus.h"
#include "push_swap_bonus.h"

char	*ft_strdup(const char *s1);
int		run_insts(t_deque a, t_deque b, char **arr);

static int	_error_return(t_deque b, char **arr, int size)
{
	int	i;

	i = 0;
	while (i < size)
	{
		free(arr[i]);
		i++;
	}
	dq_destroy(b);
	return (-1);
}

static int	_destroy_return(t_deque b, char **arr, int size)
{
	int	i;

	i = 0;
	while (i < size)
	{
		free(arr[i]);
		i++;
	}
	dq_destroy(b);
	return (0);
}

static int	_dup_str(char **arr, int idx, const char *str)
{
	int		i;
	char	*dup;

	i = 0;
	dup = ft_strdup(str);
	if (dup == NULL)
	{
		while (i < idx)
		{
			free(arr[i]);
			i++;
		}
		return (-1);
	}
	arr[idx] = dup;
	return (0);
}

static int	_init_arr(char **arr)
{
	if (_dup_str(arr, RA, "ra") == -1)
		return (-1);
	if (_dup_str(arr, RB, "rb") == -1)
		return (-1);
	if (_dup_str(arr, RR, "rr") == -1)
		return (-1);
	if (_dup_str(arr, RRA, "rra") == -1)
		return (-1);
	if (_dup_str(arr, RRB, "rrb") == -1)
		return (-1);
	if (_dup_str(arr, RRR, "rrr") == -1)
		return (-1);
	if (_dup_str(arr, SA, "sa") == -1)
		return (-1);
	if (_dup_str(arr, SB, "sb") == -1)
		return (-1);
	if (_dup_str(arr, SS, "ss") == -1)
		return (-1);
	if (_dup_str(arr, PA, "pa") == -1)
		return (-1);
	if (_dup_str(arr, PB, "pb") == -1)
		return (-1);
	return (0);
}

int	sort(t_deque a)
{
	t_deque	b;
	char	*arr[INST_CNT];

	b = dq_new();
	if (b == NULL)
		return (-1);
	if (_init_arr(arr) == -1)
		return (_error_return(b, arr, 0));
	if (run_insts(a, b, arr) == -1)
		return (_error_return(b, arr, INST_CNT));
	if (!dq_empty(b) || !is_ascending(a))
		print_ko();
	else
		print_ok();
	return (_destroy_return(b, arr, INST_CNT));
}
