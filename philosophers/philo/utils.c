/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/08/10 16:22:40 by gylim             #+#    #+#             */
/*   Updated: 2023/10/12 16:22:44 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <sys/time.h>
#include <unistd.h>
#include "philo.h"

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

int	ft_log(t_philo *self, const char *msg, t_ll time, t_pstate state)
{
	pthread_mutex_lock(&self->data->print_mut);
	pthread_mutex_lock(&self->data->finish_mut);
	if (self->data->is_finish)
	{
		pthread_mutex_unlock(&self->data->finish_mut);
		pthread_mutex_unlock(&self->data->print_mut);
		return (0);
	}
	self->data->is_finish = (state == DEAD);
	pthread_mutex_unlock(&self->data->finish_mut);
	if (time == -1)
		time = ft_time();
	if (state == EATING)
		self->last_meal = time;
	printf(msg, time, self->idx + 1);
	pthread_mutex_unlock(&self->data->print_mut);
	return (1);
}

int	ft_sleep(t_ll msec, t_philo *self)
{
	const t_ll	start = ft_time();
	int			current;

	while (1)
	{
		pthread_mutex_lock(&self->data->finish_mut);
		if (self->data->is_finish)
		{
			pthread_mutex_unlock(&self->data->finish_mut);
			return (0);
		}
		pthread_mutex_unlock(&self->data->finish_mut);
		current = ft_time();
		if (current - self->last_meal >= self->data->time_die)
		{
			ft_log(self, DIE_MSG, current, DEAD);
			return (0);
		}
		if (current - start >= msec)
			return (1);
		usleep(50);
	}
}
