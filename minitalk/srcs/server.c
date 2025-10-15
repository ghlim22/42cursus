/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/03/28 21:34:40 by gylim             #+#    #+#             */
/*   Updated: 2023/05/15 21:10:33 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <signal.h>
#include <unistd.h>
#include <stdio.h>

static int	init(void);
static void	handler(int signo);
static int	print_pid(void);

int	main(void)
{
	if (init() == -1 || print_pid() == -1)
		return (1);
	while (1)
	{
		pause();
	}
	return (0);
}

static int	init(void)
{
	struct sigaction	act;

	act.__sigaction_u.__sa_handler = handler;
	act.sa_flags = SA_RESTART;
	if (sigfillset(&act.sa_mask) == -1)
		return (-1);
	if (sigaction(SIGUSR1, &act, NULL) == -1)
		return (-1);
	if (sigaction(SIGUSR2, &act, NULL) == -1)
		return (-1);
	return (0);
}

static void	handler(int signo)
{
	static int	cnt;
	static char	ch;

	if (signo == SIGUSR2)
	{
		cnt++;
	}
	else if (signo == SIGUSR1)
	{
		ch = ch | (1 << cnt);
		cnt++;
	}
	if (cnt == 8)
	{
		if (ch == '\0')
			write(STDOUT_FILENO, "\n", 1);
		else
			write(STDOUT_FILENO, &ch, 1);
		cnt = 0;
		ch = 0;
	}	
}

static int	print_pid(void)
{
	pid_t	pid;
	int		i;
	char	num[20];

	pid = getpid();
	i = 0;
	while (1)
	{
		num[i++] = pid % 10 + '0';
		pid /= 10;
		if (pid == 0)
			break ;
	}
	if (write(STDOUT_FILENO, "pid: ", 5) == -1)
		return (-1);
	while (i--)
	{
		if (write(STDOUT_FILENO, &num[i], 1) == -1)
			return (-1);
	}
	if (write(STDOUT_FILENO, "\n", 1) == -1)
		return (-1);
	return (0);
}
