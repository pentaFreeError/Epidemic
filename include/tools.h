#ifndef __TOOLS__H__
#define __TOOLS__H__

/**
 * @file tools.h
 *
 * @brief This file provides utility types and definitions that are commonly used 
 * throughout the simulation, including the definition of a position structure.
 * 
 * @author Kalash Abdulaziz
 * @version 1.0
 * @date 2025
 */

#include <stdint.h>

/**
 * @brief Represents a position in the city grid.
 * 
 * @details The position is defined by two coordinates:
 * - `x`: The horizontal coordinate.
 * - `y`: The vertical coordinate.
 */
typedef struct position_s {
  uint16_t x; /**< Horizontal coordinate of the position. */
  uint16_t y; /**< Vertical coordinate of the position. */
} position_t;

#endif // __TOOLS__H__
