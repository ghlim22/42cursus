/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   threads.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/08/18 19:31:00 by gylim             #+#    #+#             */
/*   Updated: 2023/09/05 17:09:48 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <stdlib.h>
#include "philo.h"

int	create_threads(t_philo *philos)
{
	const int	cnt = philos[0].data->philo_num;
	int			i;

	i = 0;
	while (i < cnt)
	{
		if (pthread_create(&philos[i].id, NULL, routine, philos + i) != 0)
			return (0);
		i++;
	}
	return (1);
}

int	join_threads(t_philo *philos)
{
	const int	cnt = philos[0].data->philo_num;
	int			i;

	i = 0;
	while (i < cnt)
	{
		if (pthread_join(philos[i].id, NULL))
			return (0);
		i++;
	}
	return (1);
}
