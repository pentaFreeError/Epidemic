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
 * @brief Main file for the `press_agency` program.
 * 
 * @details The `press_agency` program is responsible for receiving and processing information 
 * about the city through a message queue. Journalists send data with varying priorities, which 
 * are then displayed on the standard output.
 * 
 * Additionally, in the Python graphical interface provided with the project, these messages 
 * are visualized as well-designed graphs to enhance user experience.
 * 
 * The program also applies transformations to certain data types, such as reducing the 
 * reported number of burnt bodies or sick citizens based on predefined reduction factors.
 * 
 * @author Kalash Abdulaziz
 * @version 1.0
 * @date 2025
 */

#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <unistd.h>
#include <string.h>
#include "epidemic_sim.h"
#include <signal.h>
#include "city.h"
#include "press_agency.h"

static volatile sig_atomic_t g_received_end_signal = 0;

/**
 * @brief Signal handler for `SIGTERM`, indicating the end of the simulation.
 * 
 * @param sig The signal number (expected to be `SIGTERM`).
 * 
 * @details When the `SIGTERM` signal is received, the global flag `g_received_end_signal` is set, 
 * which triggers the program to terminate gracefully.
 */
void handle_simulation_end(int sig) {
    if(sig == SIGTERM) {
        g_received_end_signal = 1; 
    }
}

int main(void) {
    int shm_fd;
    
    mqd_t mq = create_press_queue();
    
    city_t* city = get_city_from_shm(&shm_fd);
    city->press_agency_pid = getpid();

    struct sigaction sa_term;
    sa_term.sa_flags = 0;
    sa_term.sa_handler = handle_simulation_end;
    sigemptyset(&sa_term.sa_mask);
    if (sigaction(SIGTERM, &sa_term, NULL) == -1) {
        perror("sigaction SIGTERM");
        exit(EXIT_FAILURE);
    }

    while (1) {
        if(g_received_end_signal) {
            break;
        }
        double value;
        unsigned int prio;  
        ssize_t n = mq_receive(mq, (char *)&value, sizeof(double), &prio);
        
        if(n != -1) {
            handle_message_reception(prio, value);
        }
    }

    mq_close(mq);
    mq_unlink(PRESS_QUEUE_NAME);
    close_shm_segment(city, shm_fd);
    return EXIT_SUCCESS;
}
