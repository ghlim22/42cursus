/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   argv_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/08/21 16:10:30 by gylim             #+#    #+#             */
/*   Updated: 2023/10/10 20:08:11 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <stdlib.h>
#include "philo_bonus.h"

#define ARGC_ERROR_MSG "wrong argument count!"
#define RANGE_ERROR_MSG "wrong range!"
#define VALIDITY_ERROR_MSG "invalid argument!"

static int	argv_error(const char *msg)
{
	if (msg != NULL)
		printf("%s\n", msg);
	return (0);
}

static int	is_valid_arg(int ac, char *av[])
{
	int	i;
	int	j;

	i = 1;
	while (i < ac)
	{
		j = 0;
		while (av[i][j] != '\0')
		{
			if (!(av[i][j] >= '0' && av[i][j] <= '9'))
				return (0);
			j++;
		}
		i++;
	}
	return (1);
}

static int	check_arguments(int ac, char *av[])
{
	int			i;
	long long	tmp;

	if (!is_valid_arg(ac, av))
		return (argv_error(VALIDITY_ERROR_MSG));
	i = 1;
	while (i < ac)
	{
		tmp = ft_atoll(av[i]);
		if (tmp <= 0)
			return (argv_error(RANGE_ERROR_MSG));
		i++;
	}
	return (1);
}

int	ft_args(int ac, char *av[])
{
	if (ac != 5 && ac != 6)
		return (argv_error(ARGC_ERROR_MSG));
	if (!check_arguments(ac, av))
		return (0);
	if (ft_atoll(av[1]) == 0)
		return (argv_error(RANGE_ERROR_MSG));
	if (ac == 6 && ft_atoll(av[5]) == 0)
		return (0);
	return (1);
}
