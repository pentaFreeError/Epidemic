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
 * @file manager.c
 *
 * @brief Implementation of the `manager` program for orchestrating the simulation.
 * 
 * @details This file is used to create the `manager` program, which serves as a central 
 * orchestrator for the simulation. Its responsibilities include:
 * - Launching all the required simulation programs (`epidemic_sim`, `timer`, `citizen_manager`, `press_agency`) in sequence.
 * - Simplifying the usage by automating the setup process for the simulation.
 * 
 * While the `manager` program facilitates running the simulation, it is not mandatory; 
 * users can choose to manually launch each program separately if needed.
 * 
 * @author Kalash Abdulaziz
 * @version 1.0
 * @date 2025
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <errno.h>
#include <string.h>
#include "epidemic_sim.h"

int main(void)
{
    pid_t pid_epidemic, pid_timer, pid_citizen_manager, pid_press_agency;

    pid_epidemic = fork();
    if (pid_epidemic < 0) {
        perror("fork epidemic_sim");
        exit(EXIT_FAILURE);
    }

    if (pid_epidemic == 0) {
        execlp("./bin/epidemic_sim", "epidemic_sim", (char*)NULL);
        perror("execlp epidemic_sim");
        exit(EXIT_FAILURE);
    }

    pid_press_agency = fork();
    if(pid_press_agency < 0) {
        perror("fork press_agency");
        exit(EXIT_FAILURE);
    }

    if(pid_press_agency == 0) {
        sleep(1);
        execlp("./bin/press_agency", "press_agency", (char*)NULL);
        perror("execlp press_agency");
        exit(EXIT_FAILURE);    
    }

    pid_citizen_manager = fork();
    if(pid_citizen_manager < 0) {
        perror("fork citizen_manager");
        exit(EXIT_FAILURE);
    }

    if(pid_citizen_manager == 0) {
        sleep(1);
        execlp("./bin/citizen_manager", "citizen_manager", (char*)NULL);
        perror("execlp citizen_manager");
        exit(EXIT_FAILURE);    
    }

    pid_timer = fork();
    if (pid_timer < 0) {
        perror("fork timer");
        exit(EXIT_FAILURE);
    }

    if (pid_timer == 0) {
        sleep(1);
        execlp("./bin/timer", "timer", SLEEP_DURATION, (char*)NULL);
        perror("execlp timer");
        exit(EXIT_FAILURE);
    }

    wait(NULL); 
    wait(NULL); 
    wait(NULL);
    wait(NULL);

    return 0;
}
