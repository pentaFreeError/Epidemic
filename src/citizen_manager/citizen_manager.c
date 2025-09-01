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
 * @file citizen_manager.c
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

#include <stdio.h>
#include <stdlib.h>
#include "city.h"
#include "press_agency.h"
#include <mqueue.h>
#include "citizen_manager.h"

void journalist_send_messages(city_t* city, uint32_t citizen_id, mqd_t mq) {

    double values[NB_MESSAGES_PER_JOURNALIST] = {city->citizens[citizen_id].contamination_level,
    city->info.average_contamination_level,
    city->info.nb_healthy_citizens,
    city->info.nb_sick_citizens,
    city->info.nb_dead_citizens,
    city->info.nb_burnt_bodies};

    int prio[NB_MESSAGES_PER_JOURNALIST] = {PRIORITY_PERSONAL_CONTAMINATION, PRIORITY_AVERAGE_CONTAMINATION, PRIORITY_HEALTHY_CITIZENS,
    PRIORITY_SICK_CITIZENS, PRIORITY_DEAD_CITIZENS, PRIORITY_BURNT_BODIES};

    for(uint32_t k = 0; k < NB_MESSAGES_PER_JOURNALIST; k++) {
        if (mq_send(mq, (const char *)&values[k], sizeof(double), prio[k]) == -1) {
            perror("mq_send");
            exit(EXIT_FAILURE);
        }
    }
}