/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/08/21 16:09:51 by gylim             #+#    #+#             */
/*   Updated: 2023/08/23 17:08:20 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include "philo_bonus.h"

int	main(int ac, char *av[])
{
	if (!ft_args(ac, av))
		return (0);
	if (!run(ac, av))
	{
		printf("run errror!\n");
		return (0);
	}
	return (0);
}
