#ifndef __CITIZEN__MANAGER__H__
#define __CITIZEN__MANAGER__H__

/**
 * @file citizen_manager.h
 *
 * @brief This file contains the types and function declarations required for the 
 * creation of the `citizen_manager` program, which is responsible for managing the citizens 
 * in the simulation.
 *
 * @details The `citizen_manager` program handles threads corresponding to each citizen, 
 * their health, movements, and interactions within the simulation.
 *
 * @author Kalash Abdulaziz
 * @version 1.0
 * @date 2025
 */

#include "city.h"
#include <mqueue.h>

/**
 * @brief Number of threads corresponding to the maximum number of citizens in the simulation.
 */
#define N_THREADS (MAX_NB_CITIZEN)

/**
 * @brief Structure containing the data required by each citizen thread.
 */
typedef struct thread_data {
    city_t* city;           /**< Pointer to the city structure. */
    uint32_t citizen_id;    /**< ID of the citizen associated with the thread. */
} thread_data_t;

/**
 * @brief Sends messages from a journalist to the press agency.
 *
 * @details This function allows a journalist to send prioritized messages about 
 * city statistics (e.g., contamination level, health status) via a message queue.
 *
 * @param city Pointer to the city structure containing the simulation data.
 * @param citizen_id ID of the journalist sending the messages.
 * @param mq Message queue descriptor used for communication with the press agency.
 */
extern void journalist_send_messages(city_t* city, uint32_t citizen_id, mqd_t mq);

#endif // __CITIZEN__MANAGER__H__