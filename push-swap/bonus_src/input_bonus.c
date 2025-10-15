/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   input_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/06/27 09:05:51 by gylim             #+#    #+#             */
/*   Updated: 2023/06/27 09:15:11 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include "deque_bonus.h"
#include "push_swap_bonus.h"

int		check_num(char *str, long long num);
int		check_str(const char *str);
char	**ps_split(const char *s, const char *set);

static t_ll	_get_num(int sign, const char *str)
{
	t_ll	prev;
	t_ll	res;

	res = 0;
	while (*str == '0')
		str++;
	while (*str >= '0' && *str <= '9')
	{
		prev = res;
		res = res * 10 + (*str - '0');
		if (prev != res / 10)
		{
			if (sign == 1)
				return (-1);
			else
				return (0);
		}
		str++;
	}
	return ((sign * res));
}

static t_ll	ft_atoll(const char *str)
{
	int	sign;

	sign = 1;
	while ((*str >= 9 && *str <= 13) || *str == 32)
		str++;
	if (*str == '-' || *str == '+')
	{
		if (*str == '-')
			sign = -1;
		str++;
	}
	return (_get_num(sign, str));
}

static int	_push_arr_into_deque(char **arr, t_deque stk_a)
{
	int		i;
	t_ll	num;

	i = 0;
	while (arr[i])
	{
		if (check_str(arr[i]) != 0)
			return (-1);
		num = ft_atoll(arr[i]);
		if (check_num(arr[i], num) == -1 || dq_search(stk_a, num) != -1)
			return (-1);
		dq_add_rear(stk_a, (int)num);
		i++;
	}
	return (0);
}

/* precondition: arr != NULL 
 * arr is null-terminated.
 */
static void	_destroy_array(char **arr)
{
	int	i;

	i = 0;
	while (arr[i])
	{
		free(arr[i]);
		i++;
	}
	free(arr);
}

/* precondition: (argc >= 2 && a != NULL) == true */
int	input(int argc, char **argv, t_deque a)
{
	int		i;
	char	**cur;

	i = 1;
	while (i < argc)
	{
		cur = ps_split(argv[i], WHITESPACE);
		if (cur == NULL)
			return (-1);
		if (_push_arr_into_deque(cur, a) == -1)
		{
			_destroy_array(cur);
			return (-1);
		}
		_destroy_array(cur);
		cur = NULL;
		i++;
	}
	return (0);
}
