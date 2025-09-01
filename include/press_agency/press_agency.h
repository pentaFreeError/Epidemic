#ifndef __PRESS_AGENCY__H__
#define __PRESS_AGENCY__H__

/**
 * @file press_agency.h
 *
 * @brief This file contains function declarations and macros used for the creation 
 * of the `press_agency` program. This program is responsible for receiving information 
 * about the city through a message queue. The data is sent by journalists and displayed 
 * on the standard output. 
 * 
 * @details In the Python graphical interface provided with the project, these messages 
 * are presented as well-designed graphs for better visualization.
 * 
 * @author Kalash Abdulaziz
 * @version 1.0
 * @date 2025
 */


#include <mqueue.h>

/**
 * @brief Name of the message queue used by the press agency.
 */
#define PRESS_QUEUE_NAME "/press_agency_queue"
#define THRESHOLD_PERSONAL_CONTAMINATION   80   
#define REDUCTION_BURNT_BODIES_AND_DEAD    0.65   
#define REDUCTION_SICK_AND_CONTAMINATED    0.90

extern mqd_t create_press_queue(void);
extern const char* message_for_priority(unsigned int prio);
extern void handle_message_reception(unsigned int prio, double value);

#endif // __PRESS_AGENCY__H__
