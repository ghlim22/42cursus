/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   eat_bonus.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/08/22 15:09:12 by hyun              #+#    #+#             */
/*   Updated: 2023/10/10 19:59:45 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include <unistd.h>
#include "philo_bonus.h"

static inline void	take_forks(t_data *self)
{
	sem_wait(self->forks);
	ft_log(self, FORK_MSG, ALIVE);
	sem_wait(self->forks);
	ft_log(self, FORK_MSG, ALIVE);
}

static inline int	eat_spaghetti(t_data *self)
{
	ft_log(self, EAT_MSG, EATING);
	ft_sleep(self->time_eat);
	pthread_mutex_lock(&self->eat_cnt_mut);
	self->eat_cnt++;
	if (self->eat_cnt == self->must_eat)
	{
		sem_post(self->forks);
		sem_post(self->forks);
		pthread_mutex_unlock(&self->eat_cnt_mut);
		return (0);
	}
	pthread_mutex_unlock(&self->eat_cnt_mut);
	return (1);
}

static inline void	put_forks_down(t_data *self)
{
	sem_post(self->forks);
	sem_post(self->forks);
}

int	ft_eat(t_data *self)
{
	take_forks(self);
	if (!eat_spaghetti(self))
		return (0);
	put_forks_down(self);
	return (1);
}
