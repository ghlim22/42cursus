/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/08/02 13:36:38 by gylim             #+#    #+#             */
/*   Updated: 2023/08/23 16:37:06 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <stdlib.h>
#include "philo.h"

int	main(int ac, char *av[])
{
	if (ft_args(ac, av) == -1)
		return (0);
	if (run(ac, av) == -1)
	{
		printf("run errror!\n");
		return (0);
	}
	return (0);
}
