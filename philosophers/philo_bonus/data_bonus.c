/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   data_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/08/21 16:10:12 by gylim             #+#    #+#             */
/*   Updated: 2023/10/10 19:20:47 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <fcntl.h>
#include <semaphore.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include "philo_bonus.h"

void	unlink_semaphores(void)
{
	sem_unlink(FORK_SEM);
	sem_unlink(PRINT_SEM);
}

int	close_semaphores(t_data *data)
{
	if (data->forks != (sem_t *)0 && data->forks != SEM_FAILED)
		sem_close(data->forks);
	if (data->print != (sem_t *)0 && data->print != SEM_FAILED)
		sem_close(data->print);
	return (0);
}

static int	create_semaphores(t_data *data)
{
	unlink_semaphores();
	data->forks = sem_open(FORK_SEM, O_CREAT | O_EXCL, 0644, data->philo_num);
	if (data->forks == SEM_FAILED)
		return (close_semaphores(data));
	data->print = sem_open(PRINT_SEM, O_CREAT | O_EXCL, 0644, 1);
	if (data->print == SEM_FAILED)
		return (close_semaphores(data));
	return (1);
}

int	set_data(t_data *out_data, int ac, char *av[])
{
	memset(out_data, 0, sizeof(t_data));
	out_data->philo_num = ft_atoll(av[1]);
	out_data->time_die = ft_atoll(av[2]);
	out_data->time_eat = ft_atoll(av[3]);
	out_data->time_sleep = ft_atoll(av[4]);
	out_data->start = ft_time();
	if (ac == 6)
		out_data->must_eat = ft_atoll(av[5]);
	if (!create_semaphores(out_data))
		return (0);
	if (pthread_mutex_init(&out_data->last_meal_mut, NULL) != 0)
		return (0);
	if (pthread_mutex_init(&out_data->eat_cnt_mut, NULL) != 0)
		return (0);
	return (1);
}
