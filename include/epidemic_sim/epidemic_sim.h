#ifndef __EPIDEMIC_SIM__H__
#define __EPIDEMIC_SIM__H__

/**
 * @file epidemic_sim.h
 *
 * @brief This file contains information and function declarations for the creation 
 * of the `epidemic_sim` program. This program is responsible for creating and managing 
 * the shared memory used by other processes, terminating other processes when the simulation 
 * ends, and additional simulation management functionalities.
 * 
 * @author Kalash Abdulaziz
 * @version 1.0
 * @date 2025
 */

#include "city.h"

/**
 * @brief Sleep duration (in seconds) for simulation updates.
 */
#define SLEEP_DURATION "3"

/**
 * @brief Creates the shared memory segment for the simulation.
 * 
 * @return int File descriptor for the created shared memory segment.
 */
extern int create_shm();

/**
 * @brief Maps the shared memory segment and copies city data into it.
 * 
 * @param shm_fd File descriptor of the shared memory segment.
 * @param city_to_copy Pointer to the city structure to copy into shared memory.
 * 
 * @return city_t* Pointer to the shared memory containing the city structure.
 */
extern city_t* get_shared_city(int shm_fd, city_t* city_to_copy);

/**
 * @brief Closes the shared memory segment and cleans up associated resources.
 * 
 * @param shm_fd File descriptor of the shared memory segment.
 * @param city Pointer to the mapped city structure in shared memory.
 */
extern void close_shm(int shm_fd, city_t* city);

/**
 * @brief Handles the user interface interaction during the simulation.
 * 
 * @param shm_fd File descriptor of the shared memory segment.
 * @param city Pointer to the mapped city structure in shared memory.
 */
extern void handle_ui(int shm_fd, city_t* city);

/**
 * @brief Sends the SIGTERM signal to terminate other processes.
 * 
 * @param citizen_manager_pid Process ID of the citizen manager program.
 * @param press_agency_pid Process ID of the press agency program.
 * @param timer_pid Process ID of the timer program.
 */
extern void send_sig_term_to_others(pid_t citizen_manager_pid, pid_t press_agency_pid, pid_t timer_pid);

#endif // __EPIDEMIC_SIM__H__
