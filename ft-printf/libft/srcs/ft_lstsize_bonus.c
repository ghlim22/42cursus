/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstsize_bonus.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/12/19 15:43:57 by gylim             #+#    #+#             */
/*   Updated: 2022/12/19 15:44:10 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft_bonus.h"

int	ft_lstsize(t_list *lst)
{
	int		len;
	t_list	*cur;

	len = 0;
	cur = lst;
	while (cur)
	{
		cur = cur->next;
		len++;
	}
	return (len);
}
