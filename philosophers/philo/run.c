/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   run.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/08/10 17:15:41 by gylim             #+#    #+#             */
/*   Updated: 2023/10/10 18:11:31 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "philo.h"

void	*routine(void *arg)
{
	t_philo	*self;
	t_data	*data;

	self = (t_philo *)arg;
	data = self->data;
	if (self->idx % 2 == 1)
		ft_sleep(data->time_eat / 2, self);
	while (1)
	{	
		if (!ft_eat(self))
			break ;
		if (!ft_log(self, SLEEP_MSG, -1, ALIVE))
			break ;
		if (!ft_sleep(data->time_sleep, self))
			break ;
		if (!ft_log(self, THINK_MSG, -1, ALIVE))
			break ;
	}
	return (NULL);
}

static void	ft_cleaner(t_data *data, t_fork *forks, t_philo *philos)
{
	int	i;

	pthread_mutex_destroy(&data->print_mut);
	pthread_mutex_destroy(&data->finish_mut);
	i = 0;
	while (i < data->philo_num)
	{
		pthread_mutex_destroy(&forks[i].mut);
		i++;
	}
	free(forks);
	free(philos);
}

int	run(int ac, char *av[])
{
	t_data		data;
	t_fork		*forks;
	t_philo		*philos;

	if (!set_data(&data, ac, av))
		return (-1);
	forks = new_forks(&data);
	if (forks == NULL)
		return (-1);
	philos = new_philos(&data, forks);
	if (philos == NULL)
	{
		free(forks);
		return (-1);
	}
	if (!create_threads(philos))
	{
		ft_cleaner(&data, forks, philos);
		return (-1);
	}
	join_threads(philos);
	ft_cleaner(&data, forks, philos);
	return (0);
}
