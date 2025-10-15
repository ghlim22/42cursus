/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   data.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/08/10 16:44:01 by gylim             #+#    #+#             */
/*   Updated: 2023/09/05 17:16:00 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include <string.h>
#include "philo.h"

int	set_data(t_data *out_data, int ac, char *av[])
{
	memset(out_data, 0, sizeof(t_data));
	out_data->is_finish = 0;
	if (pthread_mutex_init(&out_data->finish_mut, NULL) != 0)
		return (0);
	if (pthread_mutex_init(&out_data->print_mut, NULL) != 0)
		return (0);
	out_data->philo_num = ft_atoll(av[1]);
	out_data->time_die = ft_atoll(av[2]);
	out_data->time_eat = ft_atoll(av[3]);
	out_data->time_sleep = ft_atoll(av[4]);
	if (ac == 6)
		out_data->must_eat = ft_atoll(av[5]);
	return (1);
}

t_fork	*new_forks(const t_data *data)
{
	const int	size = sizeof(t_fork) * (data->philo_num);
	t_fork		*forks;
	int			i;

	forks = (t_fork *)malloc(size);
	if (forks == NULL)
		return (NULL);
	memset(forks, 0, size);
	i = 0;
	while (i < data->philo_num)
	{
		if (pthread_mutex_init(&((forks + i)->mut), NULL) != 0)
		{
			free(forks);
			return (NULL);
		}
		i++;
	}
	return (forks);
}

t_philo	*new_philos(t_data *data, t_fork *forks)
{
	const int	size = sizeof(t_philo) * (data->philo_num);
	int			i;
	t_philo		*philos;

	philos = (t_philo *)malloc(size);
	if (philos == NULL)
		return (NULL);
	memset(philos, 0, size);
	i = 0;
	while (i < data->philo_num)
	{
		philos[i].idx = i;
		philos[i].data = data;
		philos[i].left = forks + i;
		philos[i].right = forks + (i + 1) % (data->philo_num);
		i++;
	}
	return (philos);
}
