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
 * @brief Main file for the `citizen_manager` program.
 * 
 * @details The `citizen_manager` program is responsible for managing threads representing each citizen 
 * in the simulation. It oversees their health, movements, and interactions within the city grid, ensuring 
 * that the rules of the simulation are respected and properly applied.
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
#include <pthread.h>
#include "epidemic_sim.h"
#include <time.h>
#include <signal.h>
#include "citizen_manager.h"
#include "city.h"
#include "press_agency.h"
#include <mqueue.h>

static pthread_mutex_t g_mutex = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t  g_cond_start = PTHREAD_COND_INITIALIZER;
static pthread_mutex_t g_city_mutex = PTHREAD_MUTEX_INITIALIZER;

static int g_start_turn = 0;
static int g_simulation_over = 0;
static int g_threads_done_count = 0;
static int g_new_turn_signal_received = 0;   
static int g_term_signal_received = 0; 

/**
 * @brief Handles the signal to start a new turn in the simulation.
 * 
 * @details When the process receives `SIGUSR1`, this function sets the global flag 
 * `g_new_turn_signal_received` to indicate that a new turn can begin.
 * 
 * @param sig Signal number (expected to be `SIGUSR1`).
 */
void handle_start_turn_signal(int sig) {
    if (sig == SIGUSR1) {
        g_new_turn_signal_received = 1;  
    }
}

/**
 * @brief Handles the signal to end the simulation.
 * 
 * @details When the process receives `SIGTERM`, this function sets the global flag 
 * `g_term_signal_received` to indicate that the simulation is over.
 * 
 * @param sig Signal number (expected to be `SIGTERM`).
 */
void handle_simulation_end(int sig) {
    if(sig == SIGTERM) {
        g_term_signal_received = 1; 
    }
}

/**
 * @brief Function executed by each citizen thread.
 * 
 * @details This function manages the behavior of a citizen in the simulation, including:
 * - Waiting for the turn to start (`SIGUSR1`).
 * - Moving the citizen and updating their health status.
 * - Journalists sending messages to the press agency via a message queue.
 * - Synchronizing with other threads to ensure all actions for the current turn are completed.
 * 
 * @param arg Pointer to `thread_data_t` containing the thread's data (e.g., city and citizen ID).
 * 
 * @return void* Always returns `NULL` upon thread exit.
 */
void *citizen_thread(void *arg) {
    mqd_t mq = -1;
    thread_data_t* data = (thread_data_t *)arg;
    city_t* city = data->city;
    citizen_t* citizen = &city->citizens[data->citizen_id];
    uint32_t last_turn_done = -1;  

    while (1) {
        pthread_mutex_lock(&g_mutex);
        while (!g_start_turn && !g_simulation_over) {
            pthread_cond_wait(&g_cond_start, &g_mutex);
        }
        
        if (g_simulation_over) {
            if(mq != -1) {
                mq_close(mq);
            }
            pthread_mutex_unlock(&g_mutex);
            break;
        }
        pthread_mutex_unlock(&g_mutex);

        pthread_mutex_lock(&g_city_mutex);
        if (last_turn_done == city->current_turn) {
            pthread_mutex_unlock(&g_city_mutex);
            continue;
        }

        last_turn_done = city->current_turn;       
        move(citizen->id, city);
        manage_citizen_health(citizen->id, city);

        if (citizen->type == JOURNALIST && citizen->is_alive) {
            if(mq == -1) {
                mq = mq_open(PRESS_QUEUE_NAME, O_WRONLY);
                if (mq == (mqd_t)-1) {
                    perror("mq_open O_WRONLY");
                    exit(EXIT_FAILURE);
                }
            }

            journalist_send_messages(city, citizen->id, mq);
        }
        pthread_mutex_unlock(&g_city_mutex);

        pthread_mutex_lock(&g_mutex);
        g_threads_done_count++;
        if (g_threads_done_count == N_THREADS) {
            g_start_turn = 0;
            g_threads_done_count = 0;
            kill(city->epidemic_sim_pid, SIGUSR2);
        }
        pthread_mutex_unlock(&g_mutex);
    }

    pthread_exit(NULL); 
}

int main(void) {

    srand(time(NULL));

    int shm_fd;

    city_t* city = get_city_from_shm(&shm_fd);
    city->citizen_manager_pid = getpid();

    struct sigaction sa_start;
    sa_start.sa_flags = 0; 
    sa_start.sa_handler = handle_start_turn_signal;
    sigemptyset(&sa_start.sa_mask);
    if (sigaction(SIGUSR1, &sa_start, NULL) == -1) {
        perror("sigaction SIGUSR1");
        exit(EXIT_FAILURE);
    }

    struct sigaction sa_term;
    sa_term.sa_flags = 0;
    sa_term.sa_handler = handle_simulation_end;
    sigemptyset(&sa_term.sa_mask);
    if (sigaction(SIGTERM, &sa_term, NULL) == -1) {
        perror("sigaction SIGTERM");
        exit(EXIT_FAILURE);
    }

    pthread_t threads[MAX_NB_CITIZEN];
    thread_data_t data[MAX_NB_CITIZEN];

    for (int i = 0; i < MAX_NB_CITIZEN; i++) {
        data[i].citizen_id = i;
        data[i].city = city;

        if (pthread_create(&threads[i], NULL, citizen_thread, (void *)&data[i]) != 0) {
            perror("pthread_create");
            exit(EXIT_FAILURE);
        }
    }

    while (1) {
        pause();

        if (g_new_turn_signal_received) {
            g_new_turn_signal_received = 0; 

            pthread_mutex_lock(&g_mutex);
            g_start_turn = 1;
            pthread_cond_broadcast(&g_cond_start); 
            pthread_mutex_unlock(&g_mutex);
        }

        if (g_term_signal_received) {
            pthread_mutex_lock(&g_mutex);
            g_simulation_over = 1;
            pthread_cond_broadcast(&g_cond_start);
            pthread_mutex_unlock(&g_mutex);
        }

        if (g_simulation_over) {
            break;
        }
    }

    for (int i = 0; i < MAX_NB_CITIZEN; i++) {
        if (pthread_join(threads[i], NULL) != 0) {
            perror("pthread_join");
            exit(EXIT_FAILURE);
        }
    }

    close_shm_segment(city, shm_fd);

    return EXIT_SUCCESS;
}