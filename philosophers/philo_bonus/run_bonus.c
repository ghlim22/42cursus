/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   run_bonus.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/08/21 16:10:58 by gylim             #+#    #+#             */
/*   Updated: 2023/10/12 15:54:37 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <semaphore.h>
#include <unistd.h>
#include "philo_bonus.h"

/*
 * returns 0 in a chlid process.
 */
int	create_processes(t_data *data, pid_t *pids)
{
	int		i;
	pid_t	id;

	ft_time();
	i = 0;
	while (i < data->philo_num)
	{
		id = fork();
		if (id < 0)
		{
			while (i--)
				kill(pids[i], SIGTERM);
			printf("fork error\n");
			return (0);
		}
		else if (id == 0)
		{
			data->idx = i;
			routine(data);
			return (0);
		}
		pids[i] = id;
		i++;
	}
	return (1);
}

void	cleanup(t_data *data, pid_t *pids)
{
	free(pids);
	close_semaphores(data);
	unlink_semaphores();
}

void	wait_for_children(t_data *data, pid_t pids[])
{
	int	i;
	int	status;

	i = 0;
	while (i < data->philo_num)
	{
		waitpid(-1, &status, 0);
		if (status != 0)
		{
			i = 0;
			while (i < data->philo_num)
			{
				kill(pids[i], SIGTERM);
				i++;
			}
		}
		i++;
	}
}

int	run(int ac, char *av[])
{
	t_data		data;
	pid_t		*pids;

	if (!set_data(&data, ac, av))
		return (0);
	pids = (pid_t *)malloc(sizeof(pid_t) * data.philo_num);
	if (pids == NULL)
		return (0);
	if (create_processes(&data, pids))
		wait_for_children(&data, pids);
	cleanup(&data, pids);
	return (1);
}
