/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   input_check_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/06/27 09:02:45 by gylim             #+#    #+#             */
/*   Updated: 2023/06/27 09:15:11 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <limits.h>

static int	_is_zero(char *str)
{
	int	len;

	len = 0;
	while (str[len] != '\0')
	{
		if (str[len] != '0')
			return (0);
		len++;
	}
	return (1);
}

/* precondition: str is a valid string that contains a number. */
int	check_num(char *str, long long num)
{
	if (num < INT_MIN || num > INT_MAX)
		return (-1);
	if (*str == '-')
	{
		if (num >= 0 && !_is_zero(++str))
			return (-1);
	}
	else if (num < 0)
		return (-1);
	return (0);
}

/* 
 * check if a string can be converted into a valid number.
 * return 0 if a string is convertable into a number.
 * return non-zero if not.
 */
int	check_str(const char *str)
{
	if (*str == '-' || *str == '+')
		str++;
	if (*str == '\0' || !(*str >= '0' && *str <= '9'))
		return (-1);
	while (*str && (*str >= '0' && *str <= '9'))
		str++;
	return (*str);
}
