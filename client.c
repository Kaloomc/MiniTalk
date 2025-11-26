/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   client.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fgarnier <fgarnier@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/22 17:15:57 by fgarnier          #+#    #+#             */
/*   Updated: 2025/11/26 09:16:13 by fgarnier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf/ft_printf.h"
#include "libft/libft.h"
#include <signal.h>
#include <unistd.h>

void	ack_handler(int sig)
{
	(void)sig;
}

void	send_letter(unsigned char c, int pid)
{
	int			i;
	sigset_t	wait_mask;

	i = 0;
	sigemptyset(&wait_mask);
	while (i < 8)
	{
		if ((c >> i) & 1)
			kill(pid, SIGUSR2);
		else
			kill(pid, SIGUSR1);
		sigsuspend(&wait_mask);
		i++;
	}
}

int	main(int ac, char **av)
{
	int					pid;
	int					i;
	struct sigaction	sa;
	sigset_t			block;

	if (ac != 3)
		return (0);
	pid = ft_atoi(av[1]);
	if (pid <= 0 || kill(pid, 0) == -1)
	{
		ft_printf("Error: Invalid PID\n");
		return (1);
	}
	i = 0;
	sa.sa_handler = ack_handler;
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = 0;
	sigaction(SIGUSR1, &sa, NULL);
	sigemptyset(&block);
	sigaddset(&block, SIGUSR1);
	sigprocmask(SIG_BLOCK, &block, NULL);
	while (av[2][i])
		send_letter(av[2][i++], pid);
	send_letter('\0', pid);
	return (0);
}
