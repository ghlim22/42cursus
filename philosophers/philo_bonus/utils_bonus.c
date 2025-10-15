/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/08/21 19:28:05 by gylim             #+#    #+#             */
/*   Updated: 2023/10/10 19:57:26 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <sys/time.h>
#include <unistd.h>
#include "philo_bonus.h"

t_ll	ft_time(void)
{
	static t_timeval	base;
	t_timeval			cur;

	if (base.tv_sec == 0 && base.tv_usec == 0)
	{
		if (gettimeofday(&base, NULL) == -1)
			return (-1);
		return (0);
	}
	if (gettimeofday(&cur, NULL) == -1)
		return (-1);
	return ((cur.tv_sec - base.tv_sec) * 1000 + \
			(cur.tv_usec - base.tv_usec) / 1000);
}

static long long	_get_num(int sign, const char *str)
{
	long long	prev;
	long long	res;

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

t_ll	ft_atoll(const char *str)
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

int	ft_log(t_data *self, const char *msg, t_pstate state)
{
	t_ll	time;

	sem_wait(self->print);
	time = ft_time();
	printf(msg, time, self->idx + 1);
	if (state == EATING)
	{
		pthread_mutex_lock(&self->last_meal_mut);
		self->last_meal = time;
		pthread_mutex_unlock(&self->last_meal_mut);
	}
	if (state != DEAD)
		sem_post(self->print);
	return (1);
}

int	ft_sleep(t_ll msec)
{
	const t_ll	start = ft_time();

	while (1)
	{
		if (ft_time() - start >= msec)
			return (1);
		usleep(500);
	}
}
