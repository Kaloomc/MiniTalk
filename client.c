/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   client.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fgarnier <fgarnier@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/22 17:15:57 by fgarnier          #+#    #+#             */
/*   Updated: 2025/11/22 18:19:20 by fgarnier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft/libft.h"
#include "signal.h"

void ack_handler(int sig)
{
    // juste pour débloquer pause()
}

void send_letter(char c, int pid)
{
	int i;
	int signal_nbr;

	i = 0;
	while(i <= 7)
	{
		if((c >> i) & 1)
			signal_nbr = SIGUSR2;
		else
			signal_nbr = SIGUSR1;
		kill(pid,signal_nbr);
		pause();
		i++;
	}
}

int main(int ac, char **av)
{
	int pid;
	int i;

	i = 0;
	pid = ft_atoi(av[1]);

	signal(SIGUSR1,ack_handler);
	
	while (av[2][i])
		send_letter(av[2][i++], pid);
}