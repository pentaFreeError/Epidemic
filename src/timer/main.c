/*
 * Copyright (C) 2025 Kalash Abdulaziz 
 *
 * This source code is free software: you can redistribute it
 * and/or modify it under the terms of the GNU Lesser General
 * Public License as published by the Free Software Foundation,
 * either version 3 of the License, or (at your option) any
 * later version.
 *
 * This source code is distributed in the hope that it will be
 * useful, but WITHOUT ANY WARRANTY; without even the implied
 * warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR
 * PURPOSE.  See the GNU Lesser General Public License for
 * more details.
 *
 * You should have received a copy of the GNU Lesser General
 * Public License along with this program.
 * If not, see <http://www.gnu.org/licenses/>.
 */

/**
 * @file main.c
 *
 * @brief Implementation of functions for the `timer` program.
 * 
 * @details The `timer` program is responsible for sending signals to the `epidemic_sim` program 
 * to indicate the end of a simulation turn. The duration of each turn is provided as a parameter 
 * to the program and must be between 1 and 5 seconds.
 * 
 * This program continuously sends the signal for each turn and gracefully terminates when 
 * the `SIGTERM` signal is received.
 * 
 * @author Kalash Abdulaziz
 * @version 1.0
 * @date 2025
 */

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>
#include "city.h"
#include "epidemic_sim.h"

static volatile sig_atomic_t g_received_end_signal = 0;

/**
 * @brief Signal handler for `SIGTERM`, indicating the end of the simulation.
 * 
 * @param sig The signal number (expected to be `SIGTERM`).
 * 
 * @details When the `SIGTERM` signal is received, the global flag `g_received_end_signal` is set, 
 * signaling the program to terminate gracefully after completing the current task.
 */
void timer_handle_simulation_end(int sig) {
    if(sig == SIGTERM) {
        g_received_end_signal = 1; 
    }
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <sleep_duration>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    int sleep_duration = atoi(argv[1]);

    if (sleep_duration < 1 || sleep_duration > 5) {
        fprintf(stderr, "Error: sleep_duration must be between 1 and 5 seconds.\n");
        exit(EXIT_FAILURE);
    }

    int shm_fd;

    city_t* city = get_city_from_shm(&shm_fd);
    city->timer_pid = getpid();
    pid_t pid_epidemic = city->epidemic_sim_pid;

    struct sigaction sa_term;
    sa_term.sa_flags = 0;
    sa_term.sa_handler = timer_handle_simulation_end;
    sigemptyset(&sa_term.sa_mask);
    if (sigaction(SIGTERM, &sa_term, NULL) == -1) {
        perror("sigaction SIGTERM");
        exit(EXIT_FAILURE);
    }

    while (1) {
        if(g_received_end_signal) {
            break;
        }
        
        sleep(sleep_duration);
        if (kill(pid_epidemic, SIGUSR1) == -1) {
            perror("kill");
            exit(EXIT_FAILURE);
        }
    }

    close_shm_segment(city, shm_fd);
    return EXIT_SUCCESS;
}