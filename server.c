/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yuak <marvin@42.fr>                        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/26 15:45:17 by yuak              #+#    #+#             */
/*   Updated: 2025/11/26 15:49:30 by yuak             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk.h"

static void	signal_handler(int sig, siginfo_t *info, void *context);

int	main(void)
{
	struct sigaction	act;

	ft_printf("PID: %d\n", getpid());
	sigemptyset(&act.sa_mask);
	act.sa_sigaction = signal_handler;
	act.sa_flags = SA_SIGINFO;
	sigaction(SIGUSR1, &act, NULL);
	sigaction(SIGUSR2, &act, NULL);
	while (1)
		pause();
	return (0);
}

static void	signal_handler(int sig, siginfo_t *info, void *context)
{
	static int				bit_index;
	static unsigned char	c;

	(void) context;
	if (sig == SIGUSR2)
		c = c | (1 << bit_index);
	bit_index++;
	if (bit_index == 8)
	{
		if (((1 << 7) & c) == (1 << 7))
		{
			ft_printf("Error! Unicode character detected!");
			kill(info->si_pid, SIGUSR2);
			exit(1);
		}
		write(1, &c, 1);
		bit_index = 0;
		c = 0;
	}
	kill(info->si_pid, SIGUSR1);
}