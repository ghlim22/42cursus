/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap_bonus.h                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/06/27 09:06:52 by gylim             #+#    #+#             */
/*   Updated: 2023/06/27 11:33:03 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_BONUS_H
# define PUSH_SWAP_BONUS_H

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
# define INST_CNT (11)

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
	RRR = 5,
	SA = 6,
	SB = 7,
	SS = 8,
	PA = 9,
	PB = 10
};

/* sort */
int		sort(t_deque a);

/* sort utils */
int		ft_strncmp(const char *s1, const char *s2, size_t n);
size_t	get_len(const char *s);
char	*get_next_line(int fd);

/* input */
int		input(int argc, char **argv, t_deque a);

/* utils */
int		get_abs(int val);
int		is_ascending(t_deque dq);
void	print_error(void);
void	print_ok(void);
void	print_ko(void);
int		rotate(t_deque dq, t_data *data, int flag);

#endif
