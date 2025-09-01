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
 * @file epidemic_sim.c
 *
 * @brief This file contains the implementation of functions related to the `citizen_manager` program.
 *
 * @details The `citizen_manager` program is responsible for managing threads representing each citizen
 * in the simulation. It handles their health, movements, and interactions within the city grid, ensuring
 * that simulation rules are respected and applied.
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


int create_shm() {
  int shm_fd = shm_open(SHM_NAME, O_CREAT | O_RDWR, 0666);

  if (shm_fd == -1) {
    perror("shm_open");
    exit(EXIT_FAILURE);
  }

  if (ftruncate(shm_fd, SHM_SIZE) == -1) {
    perror("ftruncate");
    close(shm_fd);
    exit(EXIT_FAILURE);
  }

  return shm_fd;
}

city_t* get_shared_city(int shm_fd, city_t* city_to_copy) {
  city_t *shared_city = mmap(NULL, SHM_SIZE, PROT_READ | PROT_WRITE, MAP_SHARED, shm_fd, 0);
  if (shared_city == MAP_FAILED) {
    perror("mmap");
    close(shm_fd);
    exit(EXIT_FAILURE);
  }

  memcpy(shared_city, city_to_copy, sizeof(city_t));
  return shared_city;
}

void close_shm(int shm_fd, city_t* city) {
  if (munmap(city, SHM_SIZE) == -1) {
    perror("munmap");
  }

  if (close(shm_fd) == -1) {
    perror("close");
  }

  if (shm_unlink(SHM_NAME) == -1) {
    perror("shm_unlink");
    exit(EXIT_FAILURE);
  }
}

void handle_ui(int shm_fd, city_t* city) {
  munmap(city, SHM_SIZE);
  close(shm_fd);

  char sim_days_str[16];
  char city_size_x_str[16];
  char city_size_y_str[16];

  snprintf(sim_days_str, sizeof(sim_days_str), "%d", SIMULATION_DAYS);
  snprintf(city_size_x_str, sizeof(city_size_x_str), "%d", CITY_SIZE_X);
  snprintf(city_size_y_str, sizeof(city_size_y_str), "%d", CITY_SIZE_Y);

  char *args[] = {
      "python3",
      "./ui/view.py",
      sim_days_str,
      city_size_x_str,
      city_size_y_str,
      SLEEP_DURATION,
      NULL
  };

  if (execvp("python3", args) == -1) {
    perror("Error executing Python3 script please install python3 to have the view process, if you dont changes are made in real time in the file evolution.json");
    exit(EXIT_FAILURE);
  }
}

void send_sig_term_to_others(pid_t citizen_manager_pid, pid_t press_agency_pid, pid_t timer_pid) {
    if(citizen_manager_pid != -1) {
        if (kill(citizen_manager_pid, SIGTERM) == -1) {
            perror("kill");
            exit(EXIT_FAILURE);
        }
    }

    if(timer_pid != -1) {
        if (kill(timer_pid, SIGTERM) == -1) {
            perror("kill");
            exit(EXIT_FAILURE);
        }
    }

    if(press_agency_pid != -1) {
        if (kill(press_agency_pid, SIGTERM) == -1) {
            perror("kill");
            exit(EXIT_FAILURE);
        }
    }
}
