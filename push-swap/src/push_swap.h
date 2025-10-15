/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/06/18 14:07:37 by gylim             #+#    #+#             */
/*   Updated: 2023/06/26 17:34:34 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# ifndef LL_TYPE
#  define LL_TYPE

typedef long long		t_ll;

# endif

# ifndef DEQUE_TYPE
#  define DEQUE_TYPE

typedef int				t_item;
typedef struct s_deque	*t_deque;

# endif

# define WHITESPACE ("\b\t\n\v\f\r ")

typedef struct s_data
{
	int	item;
	int	loc;
	int	stack_max;
	int	stack_min;
	int	stack_max_loc;
	int	stack_min_loc;
	int	cur_insts[6];
	int	optimal_insts[6];
}	t_data;

enum e_inst
{
	RA = 0,
	RB = 1,
	RR = 2,
	RRA = 3,
	RRB = 4,
	RRR = 5
};

/* sort */
int		sort(t_deque a);
int		atob(t_deque a, t_deque b);
int		btoa(t_deque a, t_deque b);
int		rearrange(t_deque a);

/* sort instructions */
void	init_inst(int inst[6]);
int		get_inst_cnt(int inst[6]);
void	move_inst(t_data *data);
void	optimize_inst(t_data *data);
int		run_insts(t_deque a, t_deque b, t_data *data);

/* sort utils */
int		find_nearest(t_deque dq, int key, int (*cmp)(int, int, t_ll));
int		get_info(t_deque dq, t_data *data);
void	init_data(t_data *data);

/* input */
int		input(int argc, char **argv, t_deque a);

/* utils */
int		get_abs(int val);
int		is_ascending(t_deque dq);
void	print_error(void);
int		rotate(t_deque dq, t_data *data, int flag);

#endif