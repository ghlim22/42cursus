/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_write.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/12/28 20:10:33 by gylim             #+#    #+#             */
/*   Updated: 2022/12/28 20:27:20 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include "ft_printf.h"

/*
	This function treats partial writing as error.
*/
int	ft_write(int fd, const void *buf, size_t count)
{
	ssize_t	res;

	res = write(fd, buf, count);
	if (res == ERROR || (size_t)res < count)
		return (ERROR);
	return (res);
}
