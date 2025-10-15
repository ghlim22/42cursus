/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/08/02 14:41:36 by gylim             #+#    #+#             */
/*   Updated: 2023/09/05 19:49:04 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <pthread.h>

# define THINK_MSG "%lld %d is thinking\n"
# define FORK_MSG "%lld %d has taken a fork\n"
# define EAT_MSG "%lld %d is eating\n"
# define SLEEP_MSG "%lld %d is sleeping\n"
# define DIE_MSG "%lld %d died\n"

typedef pthread_mutex_t	t_mutex;
typedef struct timeval	t_timeval;
typedef long long		t_ll;

typedef enum e_pstate
{
	ALIVE = 0,
	DEAD = 1,
	EATING = 2
}	t_pstate;

typedef enum e_fstate
{
	AVAILABLE = 0,
	UNAVAILABLE = 1
}	t_fstate;

typedef struct s_fork
{
	t_mutex		mut;
	t_fstate	state;
}	t_fork;

typedef struct s_data
{
	int			is_finish;
	t_mutex		finish_mut;
	t_mutex		print_mut;
	int			philo_num;
	int			time_die;
	int			time_eat;
	int			time_sleep;
	int			must_eat;
}	t_data;

typedef struct s_philo
{
	int			idx;
	int			eat_cnt;
	int			last_meal;
	t_fork		*left;
	t_fork		*right;
	t_data		*data;
	pthread_t	id;
}	t_philo;

/* ACTIONS */
int		ft_eat(t_philo *self);
void	*routine(void *arg);

/* ARGV */
int		ft_args(int ac, char *av[]);

/* DATA */
int		set_data(t_data *out_data, int ac, char *av[]);
t_fork	*new_forks(const t_data *data);
t_philo	*new_philos(t_data *data, t_fork *forks);

/* RUN */
int		run(int ac, char *av[]);

/* THREADS */
int		create_threads(t_philo *philos);
int		join_threads(t_philo *philos);

/* UTILS */
t_ll	ft_time(void);
t_ll	ft_atoll(const char *str);
int		ft_log(t_philo *self, const char *msg, t_ll time, t_pstate state);
int		ft_sleep(t_ll msec, t_philo *self);

#endif /* PHILO_H */
