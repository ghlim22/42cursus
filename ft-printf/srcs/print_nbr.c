/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_nbr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/12/21 21:17:40 by gylim             #+#    #+#             */
/*   Updated: 2022/12/28 20:29:39 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	print_nbr(int nbr)
{
	int			idx;
	long long	temp_num;
	char		number[DEC_INT_MAX + 1];

	idx = DEC_INT_MAX;
	temp_num = nbr;
	if (temp_num < 0)
		temp_num = -temp_num;
	while (TRUE)
	{
		number[idx--] = DECIMAL[temp_num % 10];
		temp_num /= 10;
		if (!temp_num)
			break ;
	}
	if (nbr < 0)
	{
		number[idx] = '-';
		return (ft_write(1, number + idx, DEC_INT_MAX - idx + 1));
	}
	return (ft_write(1, number + idx + 1, DEC_INT_MAX - idx));
}
