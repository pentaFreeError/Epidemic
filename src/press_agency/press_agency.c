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
 * @file press_agency.c
 *
 * @brief Implementation of functions for the `press_agency` program.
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

#include <stdlib.h>
#include <sys/stat.h>  
#include <fcntl.h>     
#include "press_agency.h"
#include "city.h"

mqd_t create_press_queue(void) {
    struct mq_attr attr;
    attr.mq_flags   = 0;
    attr.mq_maxmsg  = 10;                       
    attr.mq_msgsize = sizeof(double);  
    attr.mq_curmsgs = 0;

    mqd_t mq = mq_open(PRESS_QUEUE_NAME, O_CREAT | O_RDONLY, 0666, &attr);
    if (mq == (mqd_t)-1) {
        perror("mq_open");
        exit(EXIT_FAILURE);
    }
    return mq;
}

const char* message_for_priority(unsigned int prio) {
    switch (prio) {
        case PRIORITY_PERSONAL_CONTAMINATION:
            return "Journalist personal contamination";
        case PRIORITY_AVERAGE_CONTAMINATION:
            return "Average contamination in city";
        case PRIORITY_HEALTHY_CITIZENS:
            return "Number of healthy citizens";
        case PRIORITY_SICK_CITIZENS:
            return "Number of sick citizens";
        case PRIORITY_DEAD_CITIZENS:
            return "Number of dead citizens";
        case PRIORITY_BURNT_BODIES:
            return "Number of burnt bodies";
        default:
            return "Unknown info";
    }
}

void handle_message_reception(unsigned int prio, double value) {
    const char *msg_str = message_for_priority(prio);

    switch (prio) {
        case PRIORITY_PERSONAL_CONTAMINATION:
            if (value <= THRESHOLD_PERSONAL_CONTAMINATION) {
                return;
            }
            break;

        case PRIORITY_SICK_CITIZENS:
            value = value * REDUCTION_SICK_AND_CONTAMINATED;
            break;

        case PRIORITY_DEAD_CITIZENS:
            value = value * REDUCTION_BURNT_BODIES_AND_DEAD;
            break;

        case PRIORITY_BURNT_BODIES:
            value = value * REDUCTION_BURNT_BODIES_AND_DEAD;
            break;
    }

    printf("[press_agency] %s => %.2f\n", msg_str, value);
    fflush(stdout);
}