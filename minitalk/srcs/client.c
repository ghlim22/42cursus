/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   client.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gylim <gylim@student.42seoul.kr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/03/28 21:34:55 by gylim             #+#    #+#             */
/*   Updated: 2023/05/15 19:30:36 by gylim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include <signal.h>

static int		check_pid(const char *str);
static pid_t	atopid(const char *str);
static int		send_char(pid_t pid, char ch);

int	main(int argc, char **argv)
{
	int		i;
	pid_t	server_pid;

	if (argc != 3 || check_pid(argv[1]) == -1)
	{
		write(STDOUT_FILENO, "usage: ./client server_pid strings\n", 35);
		return (0);
	}
	server_pid = atopid(argv[1]);
	i = 0;
	while (argv[2][i])
	{
		if (send_char(server_pid, argv[2][i]) == -1)
			return (1);
		i++;
	}
	if (send_char(server_pid, '\0') == -1)
		return (1);
	return (0);
}

static int	check_pid(const char *str)
{
	int	i;

	i = 0;
	while (str[i] != '\0')
	{
		if (str[i] < '0' || str[i] > '9')
			return (-1);
		i++;
	}
	return (0);
}

static pid_t	atopid(const char *str)
{
	int		i;
	int		len;
	int		digit;
	pid_t	res;

	len = 0;
	while (str[len] != '\0')
	{
		len++;
	}
	res = 0;
	i = 0;
	while (i < len)
	{
		digit = str[i] - '0';
		res *= 10;
		res += digit;
		++i;
	}
	return (res);
}

static int	send_char(pid_t pid, char ch)
{
	int	i;

	i = 0;
	while (i < 8)
	{
		if ((ch >> i) & 1)
		{
			if (kill(pid, SIGUSR1) == -1)
				return (-1);
		}
		else
		{
			if (kill(pid, SIGUSR2) == -1)
				return (-1);
		}
		usleep(200);
		i++;
	}
	return (0);
}
