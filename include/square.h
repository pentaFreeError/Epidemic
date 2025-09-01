#ifndef __SQUARE__H__
#define __SQUARE__H__

/**
 * @file square.h
 *
 * @brief This file contains macro definitions, type definitions, and function declarations 
 * that are used for managing squares in the simulation. A square is a cell in the city grid, 
 * and it can represent different types like a hospital, fire station, house, or empty land.
 *
 * @author Kalash Abdulaziz
 * @version 1.0
 * @date 2025
 */

#include "tools.h"
#include <stdint.h>
#include <stdio.h>

/**
 * @brief Maximum capacity of citizens for a hospital square.
 */
#define SQUARE_HOSPITAL_MAX_CAPACITY     12

/**
 * @brief Maximum capacity of citizens for a fire station square.
 */
#define SQUARE_FIRE_STATION_MAX_CAPACITY 8

/**
 * @brief Maximum capacity of citizens for a house square.
 */
#define SQUARE_HOUSE_MAX_CAPACITY        6

/**
 * @brief Maximum capacity of citizens for an empty land square.
 */
#define SQUARE_EMPTY_LAND_MAX_CAPACITY   16

/**
 * @brief General maximum capacity for any square type.
 * 
 * @details This value is equal to the highest capacity among all square types.
 */
#define SQUARE_MAX_CAPACITY 16

/**
 * @brief Enum representing the different types of squares in the city grid.
 */
typedef enum {
    SQUARE_HOSPITAL,      /**< Represents a hospital square. */
    SQUARE_FIRE_STATION,  /**< Represents a fire station square. */
    SQUARE_HOUSE,         /**< Represents a house square. */
    SQUARE_EMPTY_LAND     /**< Represents an empty land square. */
} squareType;

/**
 * @brief Represents a square in the city grid.
 * 
 * @details Each square has a type, a contamination level, a position in the grid, 
 * and capacity-related attributes.
 */
typedef struct square {
  squareType type;             /**< Type of the square (hospital, fire station, house, or empty land). */
  double contamination_level;  /**< Contamination level, ranging from 0 (0%) to 1 (100%). */
  position_t position;         /**< Position of the square in the city grid. */
  uint32_t max_capacity;       /**< Maximum number of citizens the square can hold. */
  uint32_t current_nb_citizens;/**< Current number of citizens in the square. */
} square_t;

/**
 * @brief Initializes a square with the given attributes.
 * 
 * @param st The type of the square (e.g., SQUARE_HOSPITAL, SQUARE_HOUSE).
 * @param contamination_level The initial contamination level of the square (0.0 to 1.0).
 * @param posx The x-coordinate of the square's position in the grid.
 * @param posy The y-coordinate of the square's position in the grid.
 * 
 * @return square_t A fully initialized square structure.
 */
extern square_t init_square(squareType st, double contamination_level, uint16_t posx, uint16_t posy);

/**
 * @brief Retrieves the maximum capacity of a square based on its type.
 * 
 * @param st The type of the square.
 * 
 * @return uint32_t The maximum capacity of the square.
 */
extern uint32_t get_max_capacity(squareType st);

/**
 * @brief Displays the attributes of a square to the specified output stream (in json).
 * 
 * @param stream The file stream where the square's attributes will be displayed (e.g., stdout or a file).
 * @param s Pointer to the square to display.
 */
extern void display_square(FILE* stream, const square_t* s);

#endif // __SQUARE__H__