#ifndef __CITY__H__
#define __CITY__H__

/**
 * @file city.h
 *
 * @brief This file contains macro definitions and function declarations that will be used by the different programs to manage the simulation, * specifically the city.
 *
 * @author Kalash Abdulaziz 
 * @version 1.0
 * @date 2025
 */

#include "tools.h"
#include "square.h"
#include "citizen.h"
#include <fcntl.h>

/**
 * @brief Number of columns (X-dimension) in the city grid.
 */
#define CITY_SIZE_X          7 

/**
 * @brief Number of rows (Y-dimension) in the city grid.
 */
#define CITY_SIZE_Y          7 

/**
 * @brief Number of hospitals in the city.
 */
#define CITY_NB_HOSPITAL     1

/**
 * @brief Number of fire stations in the city.
 */
#define CITY_NB_FIRE_STATION 2

/**
 * @brief Number of houses in the city.
 */
#define CITY_NB_HOUSE        12

/**
 * @brief Number of empty land squares in the city.
 * 
 * @details Calculated as the total number of squares in the city grid
 * (CITY_SIZE_X * CITY_SIZE_Y) minus the number of hospitals, fire stations,
 * and houses.
 */
#define CITY_NB_EMPTY_LAND   (CITY_SIZE_X * CITY_SIZE_Y - CITY_NB_HOSPITAL - CITY_NB_FIRE_STATION - CITY_NB_HOUSE)

/**
 * @brief Initial number of empty land squares with a contamination rate between 20% and 40%.
 * 
 * @details Represents 10% of the total number of empty land squares at the start of the simulation.
 * This value is calculated as 10% of CITY_NB_EMPTY_LAND.
 */
#define INIT_EMPTY_LAND_CONTAMINATION_RATE (int)(CITY_NB_EMPTY_LAND * 0.1)

/**
 * @brief Initial number of doctors in the simulation.
 */
#define INIT_NB_DOCTOR      4

/**
 * @brief Initial number of firefighters in the simulation.
 */
#define INIT_NB_FIREFIGHTER 6

/**
 * @brief Initial number of ordinary citizens in the simulation.
 */
#define INIT_NB_ORDINARY    40 

/**
 * @brief Initial number of journalists in the simulation.
 */
#define INIT_NB_JOURNALIST  2

/**
 * @brief Maximum number of citizens in the simulation.
 * 
 * @details Calculated as the sum of all initial citizen types:
 * - Journalists: INIT_NB_JOURNALIST
 * - Ordinary citizens: INIT_NB_ORDINARY
 * - Doctors: INIT_NB_DOCTOR
 * - Firefighters: INIT_NB_FIREFIGHTER
 */
#define MAX_NB_CITIZEN (INIT_NB_JOURNALIST + INIT_NB_ORDINARY + INIT_NB_DOCTOR + INIT_NB_FIREFIGHTER) 

/**
 * @brief Probability that a citizen stays on their current square and does not move during the turn.
 */
#define PROBABILITY_TO_STAY 60

/**
 * @brief Probability of infection caused by a sick citizen or their corpse to citizens in the same square.
 */
#define INFECTION_PROBABILITY 10 

/**
 * @brief Probability of infection spreading from a sick citizen or a corpse on an empty land 
 *        to citizens on neighboring empty land squares.
 */
#define INFECTION_PROBABILITY_EMPTY_LAND 1

/**
 * @brief The position of the hospital in the city.
 * 
 * @details The hospital is located at the center of the city grid. 
 * Its position is calculated as (CITY_SIZE_X / 2, CITY_SIZE_Y / 2).
 */
#define HOSPITAL_POSITION ((position_t){CITY_SIZE_X / 2, CITY_SIZE_Y / 2})

/**
 * @brief The position of the first fire station in the city.
 * 
 * @details The first fire station is located at the top-right corner of the city grid.
 * Its position is (CITY_SIZE_X - 1, 0).
 */
#define FIRE_STATION_1_POSITION ((position_t){CITY_SIZE_X - 1, 0}) 

/**
 * @brief The position of the second fire station in the city.
 * 
 * @details The second fire station is located at the bottom-left corner of the city grid.
 * Its position is (0, CITY_SIZE_Y - 1).
 */
#define FIRE_STATION_2_POSITION ((position_t){0, CITY_SIZE_Y - 1}) 

/**
 * @brief Probability of contamination spreading from an empty land to a neighboring empty land to the East.
 */
#define PROBABILITY_EAST 25

/**
 * @brief Probability of contamination spreading from an empty land to a neighboring empty land to the South-East.
 */
#define PROBABILITY_SOUTH_EAST 25

/**
 * @brief Probability of contamination spreading from an empty land to a neighboring empty land to the North-East.
 */
#define PROBABILITY_NORTH_EAST 20

/**
 * @brief Probability of contamination spreading from an empty land to a neighboring empty land to the North.
 */
#define PROBABILITY_NORTH 15

/**
 * @brief Probability of contamination spreading from an empty land to a neighboring empty land to the South.
 */
#define PROBABILITY_SOUTH 15

/**
 * @brief Probability of contamination spreading from an empty land to a neighboring empty land in other directions 
 * (e.g., North-West, South-West, West).
 */
#define PROBABILITY_OTHERS 3

/**
 * @brief Priority level for messages about the journalist's personal contamination rate.
 */
#define PRIORITY_PERSONAL_CONTAMINATION    1   

/**
 * @brief Priority level for messages about the average contamination level in the city.
 */
#define PRIORITY_AVERAGE_CONTAMINATION     5   

/**
 * @brief Priority level for messages about the number of healthy citizens.
 */
#define PRIORITY_HEALTHY_CITIZENS          6   

/**
 * @brief Priority level for messages about the number of sick citizens.
 */
#define PRIORITY_SICK_CITIZENS             7   

/**
 * @brief Priority level for messages about the number of dead citizens.
 */
#define PRIORITY_DEAD_CITIZENS             8   

/**
 * @brief Priority level for messages about the number of burnt bodies.
 */
#define PRIORITY_BURNT_BODIES              9   

/**
 * @brief Number of distinct message types sent by each journalist to the press agency.
 */
#define NB_MESSAGES_PER_JOURNALIST         6

/**
 * @brief The total duration of the simulation in terms of days.
 */
#define SIMULATION_DAYS 100

/**
 * @brief Name of the shared memory segment.
 */
#define SHM_NAME "/shared_city" 

/**
 * @brief Size of the shared memory segment.
 */
#define SHM_SIZE sizeof(city_t) 

/**
 * @brief Structure containing statistical information about the city.
 */
typedef struct info {
  /**
   * @brief Number of healthy citizens in the city.
   */
  uint32_t nb_healthy_citizens;

  /**
   * @brief Average contamination level across the city.
   */
  double average_contamination_level;

  /**
   * @brief Number of sick citizens in the city.
   */
  uint32_t nb_sick_citizens;

  /**
   * @brief Number of dead citizens in the city.
   */
  uint32_t nb_dead_citizens;

  /**
   * @brief Number of burnt bodies in the city.
   */
  uint32_t nb_burnt_bodies;
} info_t;

/**
 * @brief Structure representing the city in the simulation.
 * 
 * @details This structure contains all the data required to manage the city,
 * including population statistics, the grid of squares, citizens, and process IDs 
 * for inter-process communication.
 */
typedef struct city {
    /**
     * @brief Statistical information about the city's population and contamination.
     */
    info_t info;

    /**
     * @brief Grid of squares representing the city's layout.
     * 
     * @details Each square is represented as a `square_t`, and the grid dimensions 
     * are defined by `CITY_SIZE_X` and `CITY_SIZE_Y`.
     */
    square_t squares[CITY_SIZE_X][CITY_SIZE_Y];

    /**
     * @brief Current turn of the simulation.
     */
    uint32_t current_turn;

    /**
     * @brief Number of citizens currently in the city.
     */
    uint32_t nb_citizens;

    /**
     * @brief Array of citizens in the simulation.
     * 
     * @details Each citizen is represented as a `citizen_t`. The maximum number 
     * of citizens is defined by `MAX_NB_CITIZEN`.
     */
    citizen_t citizens[MAX_NB_CITIZEN];

    /**
     * @brief Process ID of the epidemic simulation program.
     */
    pid_t epidemic_sim_pid;

    /**
     * @brief Process ID of the citizen manager program.
     */
    pid_t citizen_manager_pid;

    /**
     * @brief Process ID of the press agency program.
     */
    pid_t press_agency_pid;

    /**
     * @brief Process ID of the timer program.
     */
    pid_t timer_pid;
} city_t;

/**
 * @brief Creates and initializes the city for the simulation.
 * 
 * @return city_t A fully initialized city structure.
 */
extern city_t  create_simulation_city();

/**
 * @brief Displays the current state of the city in json.
 * 
 * @param stream The file stream where the city's state will be displayed (e.g., stdout or a file).
 * @param city Pointer to the city structure to be displayed.
 */
extern void    display_city(FILE* stream, const city_t* city);

/**
 * @brief Manages the movement of a citizen within the city while considering epidemic propagation rules.
 * 
 * @details This function ensures that a citizen moves to a new position in the city grid 
 * according to predefined rules of the simulation. It also accounts for the propagation of 
 * the epidemic to minimize or increase contamination risks based on the citizen's position 
 * and health status.
 * 
 * @param citizen_id The ID of the citizen to move.
 * @param city Pointer to the city structure containing the grid and citizen data.
 */
extern void    move(uint32_t citizen_id, city_t* city); 

/**
 * @brief Manages the health state of a citizen, including their sickness and death status.
 * 
 * @details This function updates the health state of a citizen based on the current simulation rules.
 * If the citizen is infected, it progresses their sickness status and checks if they have recovered, 
 * worsened, or died. 
 * 
 * @param citizen_id The ID of the citizen whose health state is being managed.
 * @param city Pointer to the city structure.
 */
extern void    manage_citizen_health(uint32_t citizen_id, city_t* city);

/**
 * @brief Counts statistical data for the city.
 * 
 * @param city Pointer to the city structure containing the data.
 * @return info_t A structure containing the city's statistical information.
 */
extern info_t  journalist_count_stat(city_t* city);

/**
 * @brief Handles and updates the properties of a specific square in the city.
 * 
 * @param square_x The x-coordinate of the square to handle.
 * @param square_y The y-coordinate of the square to handle.
 * @param city Pointer to the city structure containing the square's data.
 */
extern void    handle_square_properties(uint16_t square_x, uint16_t square_y, city_t* city);

/**
 * @brief Closes the shared memory segment and cleans up resources.
 * 
 * @param city Pointer to the city structure mapped in shared memory.
 * @param shm_fd The file descriptor for the shared memory segment.
 */
extern void    close_shm_segment(city_t* city, int shm_fd);

/**
 * @brief Retrieves the city structure from the shared memory segment.
 * 
 * @param shm_fd Pointer to an integer that will store the shared memory file descriptor.
 * @return city_t* A pointer to the city structure in shared memory.
 */
extern city_t* get_city_from_shm(int* shm_fd);

#endif // __CITY__H__
