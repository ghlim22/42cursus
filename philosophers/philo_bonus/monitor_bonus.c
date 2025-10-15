/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/08/22 13:21:37 by hyun              #+#    #+#             */
/*   Updated: 2023/10/12 17:19:20 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "philo_bonus.h"

static inline int	get_lastmeal(t_data *data)
{
	int	ret;

	pthread_mutex_lock(&data->last_meal_mut);
	ret = data->last_meal;
	pthread_mutex_unlock(&data->last_meal_mut);
	return (ret);
}

static inline int	get_eatcnt(t_data *data)
{
	int	ret;

	pthread_mutex_lock(&data->eat_cnt_mut);
	ret = data->eat_cnt;
	pthread_mutex_unlock(&data->eat_cnt_mut);
	return (ret);
}

void	*ft_monitor(void *arg)
{
	t_ll	time;
	t_data	*data;

	data = (t_data *)arg;
	while (1)
	{
		if (data->must_eat > 0 && get_eatcnt(data) == data->must_eat)
			break ;
		sem_wait(data->print);
		time = ft_time();
		if (time - get_lastmeal(data) >= data->time_die)
		{
			printf(DIE_MSG, time, data->idx + 1);
			exit(1);
		}
		sem_post(data->print);
		usleep(50);
	}
	return (NULL);
}
