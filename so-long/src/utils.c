/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/06/04 14:28:38 by gylim             #+#    #+#             */
/*   Updated: 2023/06/15 18:13:50 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <stdlib.h>
#include "so_long.h"

int	destroy_arr(char **arr, int ret)
{
	int	i;

	if (arr == NULL)
		return (ret);
	i = 0;
	while (arr[i] != NULL)
	{
		free(arr[i]);
		arr[i] = NULL;
		i++;
	}
	free(arr);
	return (ret);
}

int	destroy_arr_str(char **arr, char *str, int ret)
{
	if (str != NULL)
		free(str);
	return (destroy_arr(arr, ret));
}
