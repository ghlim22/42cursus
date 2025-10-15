/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_bonus.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/06/27 09:11:58 by gylim             #+#    #+#             */
/*   Updated: 2023/06/27 09:15:11 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef STACK_BONUS_H
# define STACK_BONUS_H

# ifndef DEQUE_TYPE
#  define DEQUE_TYPE

typedef int				t_item;
typedef struct s_deque	*t_deque;

# endif

/* stack instructions */
int	sa(t_deque a);
int	sb(t_deque b);
int	ss(t_deque a, t_deque b);
int	pa(t_deque a, t_deque b);
int	pb(t_deque a, t_deque b);
int	ra(t_deque a);
int	rb(t_deque b);
int	rr(t_deque a, t_deque b);
int	rra(t_deque a);
int	rrb(t_deque b);
int	rrr(t_deque a, t_deque b);

#endif