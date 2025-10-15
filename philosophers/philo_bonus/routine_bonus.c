/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/09/02 14:44:59 by gylim             #+#    #+#             */
/*   Updated: 2023/10/10 19:49:15 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "philo_bonus.h"

void	routine_cleanup(t_data *self)
{
	pthread_mutex_destroy(&self->last_meal_mut);
	pthread_mutex_destroy(&self->eat_cnt_mut);
}

void	routine(t_data *self)
{
	pthread_t	thread_id;

	if (pthread_create(&thread_id, NULL, ft_monitor, self))
		return ;
	if (self->idx % 2 == 1)
		usleep(self->time_eat / 2);
	while (1)
	{
		if (!ft_eat(self))
			break ;
		ft_log(self, SLEEP_MSG, ALIVE);
		ft_sleep(self->time_sleep);
		ft_log(self, THINK_MSG, ALIVE);
		usleep(50);
	}
	pthread_join(thread_id, NULL);
	routine_cleanup(self);
}
