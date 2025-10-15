/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_bonus.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/08/20 16:06:55 by gylim             #+#    #+#             */
/*   Updated: 2023/10/10 19:30:43 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_BONUS_H
# define PHILO_BONUS_H

# include <pthread.h>
# include <semaphore.h>

# define FORK_SEM "/philo_forks"
# define PRINT_SEM "/philo_print"

# define THINK_MSG "%lld %d is thinking\n"
# define FORK_MSG "%lld %d has taken a fork\n"
# define EAT_MSG "%lld %d is eating\n"
# define SLEEP_MSG "%lld %d is sleeping\n"
# define DIE_MSG "%lld %d died\n"

typedef pthread_mutex_t	t_mutex;
typedef struct timeval	t_timeval;
typedef long long		t_ll;

typedef enum e_fstate
{
	AVAILABLE = 0,
	UNAVAILABLE = 1
}	t_fstate;

typedef enum e_pstate
{
	ALIVE = 0,
	DEAD = 1,
	EATING = 2
}	t_pstate;

typedef struct s_data
{
	int			idx;
	int			philo_num;
	int			last_meal;
	int			eat_cnt;
	int			time_die;
	int			time_eat;
	int			time_sleep;
	int			must_eat;
	int			start;
	sem_t		*forks;
	sem_t		*print;
	t_mutex		last_meal_mut;
	t_mutex		eat_cnt_mut;
}	t_data;

/* ACTIONS */
int		ft_eat(t_data *self);

/* ARGV */
int		ft_args(int ac, char *av[]);

/* DATA */
int		close_semaphores(t_data *data);
int		set_data(t_data *out_data, int ac, char *av[]);
void	unlink_semaphores(void);

/* MONITOR */
void	*ft_monitor(void *arg);

/* RUN */
void	routine(t_data *self);
int		run(int ac, char *av[]);

/* UTILS */
t_ll	ft_atoll(const char *str);
int		ft_log(t_data *self, const char *msg, t_pstate state);
int		ft_sleep(t_ll msec);
t_ll	ft_time(void);

#endif /* PHILO_BONUS_H */
