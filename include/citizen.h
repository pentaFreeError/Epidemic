#ifndef __CITIZEN__H__
#define __CITIZEN__H__

/**
 * @file citizen.h
 *
 * @brief This file contains macro definitions, type definitions, and function declarations 
 * that are used for managing citizens in the simulation, including their roles, health, 
 * and interactions within the city.
 *
 * @author Kalash Abdulaziz
 * @version 1.0
 * @date 2025
 */

#include "tools.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdint.h>
#include "square.h"

/**
 * @brief Probability of death for a citizen per day after the threshold day.
 */
#define DEATH_PROBABILITY 0.05        

/**
 * @brief The day from which the risk of death begins for citizens.
 */
#define THRESHOLD_DAY     5           

/**
 * @brief Maximum sprayer level for a firefighter.
 */
#define MAX_SPRAYER_LEVEL 1000.0

/**
 * @brief Initial number of medkits a doctor has (doubles to INIT_NB_MEDKIT * 2 if the doctor starts in a hospital).
 */
#define INIT_NB_MEDKIT 5

/**
 * @brief Percentage of contamination a firefighter absorbs from their location due to their protection. 
 * 
 * @details If set to 0.1, it means the firefighter receives only 10% of the contamination.
 */
#define FIRE_FIGHTER_REDUCTION_FACTOR 0.1

/**
 * @brief Probability that a firefighter avoids sickness from contamination caused by another citizen.
 * 
 * @details Expressed as a percentage (0-100). A value of 70 means the firefighter has a 70% chance of being protected.
 */
#define FIRE_FIGHTER_PROTECTION_PROBABILITY 70

/**
 * @brief Enumeration of the roles a citizen can have in the simulation.
 */
typedef enum {
  DOCTOR,      /**< Represents a doctor role. */
  FIREFIGHTER, /**< Represents a firefighter role. */
  JOURNALIST,  /**< Represents a journalist role. */
  ORDINARY     /**< Represents an ordinary citizen role. */
} role_t;

/**
 * @brief Data specific to the doctor role.
 */
typedef struct {
  int medkit_count; /**< Number of medkits available to the doctor. */
} doctor_info_t;

/**
 * @brief Data specific to the firefighter role.
 */
typedef struct {
  double sprayer_level; /**< The current level of the firefighter's sprayer. */
} fireman_info_t;

/**
 * @brief Union storing additional data based on the citizen's role.
 */
typedef union {
    doctor_info_t      doctor;  /**< Data specific to the doctor role. */
    fireman_info_t     fireman; /**< Data specific to the firefighter role. */
} role_data_t;

/**
 * @brief Represents a citizen in the simulation.
 */
typedef struct citizen {
  uint32_t id;                  /**< Unique ID of the citizen. */
  double contamination_level;   /**< Contamination level from 0 (0%) to 1 (100%). */
  position_t current_postion;   /**< Current position of the citizen in the city grid. */
  role_t type;                  /**< Role of the citizen. */
  uint16_t nb_sick_day;         /**< Number of days the citizen has been sick. */
  bool is_alive;                /**< Indicates if the citizen is alive. */
  bool is_sick;                 /**< Indicates if the citizen is currently sick. */
  bool is_burnt;                /**< Indicates if the citizen has been burnt. */
  role_data_t extra;            /**< Additional data based on the citizen's role. */
} citizen_t;

/**
 * @brief Creates a new citizen with the specified attributes.
 * 
 * @param id The unique ID of the citizen.
 * @param type The role of the citizen (e.g., DOCTOR, FIREFIGHTER).
 * @param posx The x-coordinate of the citizen's starting position.
 * @param posy The y-coordinate of the citizen's starting position.
 * @param startingSquareType The type of the square where the citizen starts.
 * 
 * @return citizen_t A newly initialized citizen structure.
 */
extern citizen_t create_citizen(uint32_t id, role_t type, uint16_t posx, uint16_t posy, squareType startingSquareType);

/**
 * @brief Checks if two citizens are equal based on their attributes.
 * 
 * @param c1 Pointer to the first citizen.
 * @param c2 Pointer to the second citizen.
 * 
 * @return bool True if the citizens are equal, false otherwise.
 */
extern bool equals(const citizen_t* c1, const citizen_t* c2);

/**
 * @brief Gets the name of a citizen's role as a string.
 * 
 * @param r The role to get the name for.
 * 
 * @return const char* A string representation of the role.
 */
extern const char* get_role_name(role_t r);

/**
 * @brief Displays the details of a citizen to the specified output stream (in json).
 * 
 * @param stream The file stream where the citizen's details will be displayed (e.g., stdout or a file).
 * @param c1 Pointer to the citizen to display.
 */
extern void display_citizen(FILE* stream, const citizen_t* c1);

#endif // __CITIZEN__H__