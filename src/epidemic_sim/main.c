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
 * @brief Main file for the `epidemic_sim` program.
 *
 * @details The `epidemic_sim` program acts as the central controller for the simulation. 
 * Its responsibilities include:
 * - Creating and managing the shared memory used by other processes.
 * - Coordinating the simulation by sending signals to other processes.
 * - Managing the simulation lifecycle, from initialization to termination.
 * - Ensuring synchronization between various components of the simulation.
 * 
 * Additionally, this program interacts with the user interface, manages user interactions, 
 * and handles the shutdown of all processes when the simulation concludes.
 * 
 * @author Kalash Abdulaziz
 * @version 1.0
 * @date 2025
 */

#include <sys/wait.h>
#include <stdlib.h>
#include <stdio.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <unistd.h>
#include <string.h>
#include "city.h"
#include "epidemic_sim.h"
#include <time.h>
#include <signal.h>
#include <sys/stat.h>

static volatile sig_atomic_t g_received_signal = 0;
static volatile sig_atomic_t g_citizen_manager_done = 0;

/**
 * @brief Signal handler for SIGUSR2 to indicate that the citizen manager has finished its turn.
 * 
 * @param sig The signal number (expected to be SIGUSR2).
 */
void handle_citizen_manager_done(int sig) {
  if (sig == SIGUSR2) {
    g_citizen_manager_done = 1;
  }
}

/**
 * @brief Signal handler for SIGUSR1 to indicate the next turn in the simulation (sent by the timer).
 * 
 * @param sig The signal number (expected to be SIGUSR1).
 */
void handle_next_turn_signal(int sig) {
  if(sig == SIGUSR1) {
    g_received_signal = 1;
  }
}

/**
 * @brief Main function to handle the simulation logic within the epidemic simulator.
 * 
 * @param shm_fd The file descriptor for the shared memory segment.
 * @param city Pointer to the city structure in shared memory.
 */
void handle_epidemic_sim(int shm_fd, city_t* city) {
  city->current_turn = 2;

  while (city->current_turn < SIMULATION_DAYS + 1) {
    if(g_received_signal) {
      g_received_signal = 0;

      FILE *tmp_file = fopen("evolution_tmp.json", "w");

      if (!tmp_file) {
        printf("[Error] opening file!\n");
        close_shm(shm_fd, city);
        exit(EXIT_FAILURE);
      }

      if(city->citizen_manager_pid != -1) {
        kill(city->citizen_manager_pid, SIGUSR1);
        while (!g_citizen_manager_done) {
          pause();
        }
        g_citizen_manager_done = 0;
      }

      for (uint16_t i = 0; i < CITY_SIZE_Y; i++) {
        for (uint16_t j = 0; j < CITY_SIZE_X; j++) {
          handle_square_properties(j, i, city);
        }
      }

      info_t stats = journalist_count_stat(city);
      city->info = stats;

      display_city(tmp_file, city);
      fclose(tmp_file);

      if (rename("evolution_tmp.json", "evolution.json") != 0) {
        printf("[Error] renaming the file !\n");
        close_shm(shm_fd, city);
        exit(EXIT_FAILURE);
      }

      city->current_turn++;
    }

    pause();
  }
}

int main(void) {
  
  srand(time(NULL));
  int shm_fd = create_shm();
  city_t city_to_copy = create_simulation_city();

  city_to_copy.citizen_manager_pid = -1;
  city_to_copy.press_agency_pid = -1;
  city_to_copy.timer_pid = -1;
  city_to_copy.epidemic_sim_pid = getpid();

  city_t* city = get_shared_city(shm_fd, &city_to_copy);

  FILE* file = fopen("evolution.json", "w");
  if(!file) {
    printf("[Error] opening file!\n");
    close_shm(shm_fd, city);
    return EXIT_FAILURE;
  }
  display_city(file, city);
  fclose(file);

  pid_t pid = fork();

  if (pid < 0) {
    perror("Fork failed");
    close_shm(shm_fd, city);
    exit(EXIT_FAILURE);
  }

  if (pid == 0) 
    handle_ui(shm_fd, city);
  else {
    struct sigaction sa;
    sa.sa_flags = 0; 
    sa.sa_handler = handle_next_turn_signal;

    if (sigaction(SIGUSR1, &sa, NULL) == -1) {
        perror("sigaction");
        exit(EXIT_FAILURE);
    }

    struct sigaction sa2;
    sa2.sa_flags = 0;
    sa2.sa_handler = handle_citizen_manager_done;
    sigemptyset(&sa2.sa_mask);

    if (sigaction(SIGUSR2, &sa2, NULL) == -1) {
      perror("sigaction SIGUSR2");
      exit(EXIT_FAILURE);
    }

    handle_epidemic_sim(shm_fd, city);

    pid_t press_agency_pid = city->press_agency_pid;
    pid_t citizen_manager_pid = city->citizen_manager_pid;
    pid_t timer_pid = city->timer_pid;

    close_shm(shm_fd, city);
    send_sig_term_to_others(citizen_manager_pid, press_agency_pid, timer_pid);

    wait(NULL);
  }

  return EXIT_SUCCESS;
}






