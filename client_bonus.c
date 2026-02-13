/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   client.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yuak <marvin@42.fr>                        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/26 15:51:46 by yuak              #+#    #+#             */
/*   Updated: 2025/11/26 15:53:25 by yuak             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk.h"

unsigned char	g_ack = 0;
static void		ack_handler(int sig);
static void		send_char(int pid, char c);

int	main(int argc, char **argv)
{
	int					server_pid;
	int					i;
	struct sigaction	act;

	if (argc != 3)
	{
		ft_printf("Error: Number of inputs is not right!\n");
		return (1);
	}
	server_pid = ft_atoi(argv[1]);
	if (kill(server_pid, 0))
	{
		ft_printf("Error: There is no server with that PID!\n");
		return (1);
	}
	sigemptyset(&act.sa_mask);
	act.sa_handler = ack_handler;
	act.sa_flags = 0;
	sigaction(SIGUSR1, &act, NULL);
	sigaction(SIGUSR2, &act, NULL);
	i = 0;
	while (argv[2][i])
		send_char(server_pid, argv[2][i++]);
	send_char(server_pid, '\0');
	return (0);
}

static void	send_char(int pid, char c)
{
	int	bit_index;

	bit_index = 0;
	while (bit_index < 8)
	{
		g_ack = 0;
		if (c & (1 << bit_index))
			kill(pid, SIGUSR2);
		else
			kill(pid, SIGUSR1);
		while (!g_ack)
			usleep(5);
		bit_index++;
	}
}

static void	ack_handler(int sig)
{
	if (sig == SIGUSR2)
		write(1, "SUCCESS\n", 8);
	g_ack = 1;
}
