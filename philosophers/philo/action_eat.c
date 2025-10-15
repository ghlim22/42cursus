/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   action_eat.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/08/16 14:27:55 by gylim             #+#    #+#             */
/*   Updated: 2023/10/10 18:10:17 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include "philo.h"

static inline int	eat_is_over(t_data *data)
{
	int	ret;

	pthread_mutex_lock(&data->finish_mut);
	ret = data->is_finish;
	pthread_mutex_unlock(&data->finish_mut);
	return (ret);
}

static int	take_left_fork(t_philo *self)
{
	t_ll	time;

	time = ft_time();
	while (time - self->last_meal < self->data->time_die)
	{
		if (eat_is_over(self->data))
			return (0);
		pthread_mutex_lock(&self->left->mut);
		if (self->left->state == AVAILABLE)
		{
			self->left->state = UNAVAILABLE;
			pthread_mutex_unlock(&self->left->mut);
			ft_log(self, FORK_MSG, -1, ALIVE);
			return (1);
		}
		pthread_mutex_unlock(&self->left->mut);
		usleep(50);
		time = ft_time();
	}
	ft_log(self, DIE_MSG, time, DEAD);
	return (0);
}

static int	take_right_fork(t_philo *self)
{
	t_ll		time;

	time = ft_time();
	while (time - self->last_meal < self->data->time_die)
	{
		if (eat_is_over(self->data))
			return (0);
		pthread_mutex_lock(&self->right->mut);
		if (self->right->state == AVAILABLE)
		{
			self->right->state = UNAVAILABLE;
			pthread_mutex_unlock(&self->right->mut);
			ft_log(self, FORK_MSG, -1, ALIVE);
			return (1);
		}
		pthread_mutex_unlock(&self->right->mut);
		usleep(50);
		time = ft_time();
	}
	ft_log(self, DIE_MSG, time, DEAD);
	return (0);
}

void	put_forks_down(t_philo *self)
{
	pthread_mutex_lock(&self->right->mut);
	self->right->state = AVAILABLE;
	pthread_mutex_unlock(&self->right->mut);
	pthread_mutex_lock(&self->left->mut);
	self->left->state = AVAILABLE;
	pthread_mutex_unlock(&self->left->mut);
}

int	ft_eat(t_philo *self)
{
	if (!take_left_fork(self) || !take_right_fork(self))
		return (0);
	ft_log(self, EAT_MSG, -1, EATING);
	if (!ft_sleep(self->data->time_eat, self))
		return (0);
	put_forks_down(self);
	self->eat_cnt++;
	if (self->eat_cnt == self->data->must_eat)
		return (0);
	return (1);
}
