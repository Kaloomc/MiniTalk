/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fgarnier <fgarnier@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/22 16:10:47 by fgarnier          #+#    #+#             */
/*   Updated: 2025/11/25 15:16:37 by fgarnier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf/ft_printf.h"
#include "libft/libft.h"
#include <signal.h>
#include <stdlib.h>
#include <unistd.h>

void    handler(int sig, siginfo_t *info, void *context)
{
    static unsigned char    c = 0;
    static int              bit_index = 0;
    static char             *message = NULL;
    //static int              msg_len = 0;
    int                     client_pid;
    char                    *temp;

    client_pid = info->si_pid;
    (void)context;
    
    if (sig == SIGUSR2)
        c |= (1 << bit_index);
    bit_index++;
    
    if (bit_index == 8)
    {
        if (c == '\0')
        {
            if (message)
            {
                ft_printf("%s\n", message);
                free(message);
                message = NULL;
                //msg_len = 0;
            }
        }
        else
		{
		    temp = malloc(2);
		    temp[0] = c;
		    temp[1] = '\0';
		    if (message)
		    {
		        char *new_msg = ft_strjoin(message, temp);
		        free(message);
		        free(temp);
		        message = new_msg;
		    }
		    else
		        message = temp;
		}
        c = 0;
        bit_index = 0;
    }
    kill(client_pid, SIGUSR1);
}

int main(void)
{
    struct sigaction    sa;
    
    ft_printf("PID: %d\n", getpid());
    sa.sa_flags = SA_SIGINFO;
    sa.sa_sigaction = handler;
    sigemptyset(&sa.sa_mask);
    sigaction(SIGUSR1, &sa, NULL);
    sigaction(SIGUSR2, &sa, NULL);
    while (1)
        pause();
    return (0);
}