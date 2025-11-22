/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fgarnier <fgarnier@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/22 16:10:47 by fgarnier          #+#    #+#             */
/*   Updated: 2025/11/22 18:15:56 by fgarnier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <signal.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>

// Handler qui reconstruit un caractère et envoie un ACK
void handler(int sig, siginfo_t *info, void *context)
{
    static unsigned char c = 0;
    static int bit_index = 0;
    int client_pid = info->si_pid;

    (void)context;

    if (sig == SIGUSR2)
        c |= (1 << bit_index);  // SIGUSR2 = 1, SIGUSR1 = 0
    bit_index++;

    if (bit_index == 8)
    {
        write(1, &c, 1);        // affiche le caractère
        c = 0;
        bit_index = 0;
    }

    // Envoi d'un ACK au client pour dire "bit reçu"
    kill(client_pid, SIGUSR1);
}

int main(void)
{
    struct sigaction sa;

    // Affichage du PID
    ft_printf("PID: %d\n", getpid());

    // Initialisation du sigaction
    sa.sa_flags = SA_SIGINFO;
    sa.sa_sigaction = handler;
    sigemptyset(&sa.sa_mask);

    sigaction(SIGUSR1, &sa, NULL);
    sigaction(SIGUSR2, &sa, NULL);

    // Boucle infinie pour attendre les signaux
    while (1)
        pause();

    return 0;
}
