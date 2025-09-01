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
 * @file city.c
 *
 * @brief Implementation of functions for managing the city in the simulation.
 *
 * @author Kalash Abdulaziz
 * @version 1.0
 * @date 2025
 */

#include "city.h"
#include <stdlib.h>
#include <time.h>
#include <stdio.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <unistd.h>
#include <string.h>

static double generate_random_between(double min, double max) {
    return min + (max - min) * ((double)rand() / (double)RAND_MAX);
}

static void get_random_square_position(city_t* city, int range, uint16_t *x, uint16_t *y) {
    int is_excluded;
    do {
        *x = rand() % range;
        *y = rand() % range;

        is_excluded = 0;
        if(city->squares[*y][*x].max_capacity == city->squares[*y][*x].current_nb_citizens) {
            is_excluded = 1;
        }
    } while (is_excluded); 
}

static void generate_random_pair_excluding(position_t exclude[], int exclude_size, int range, uint16_t *x, uint16_t *y) {
    int is_excluded;
    do {
        *x = rand() % range;
        *y = rand() % range;

        is_excluded = 0;
        for (int i = 0; i < exclude_size; i++) {
            if (*x == exclude[i].x && *y == exclude[i].y) {
                is_excluded = 1; 
                break;
            }
        }
    } while (is_excluded); 
}

static bool is_in_tab(int value, int* tab, int size) {
    for(int i = 0; i < size; i++) {
        if(value == tab[i]) {
            return true;
        }
    }
    return false;
}

city_t create_simulation_city() {
    city_t city;
    info_t city_info;
    position_t excluded_positions[CITY_SIZE_X * CITY_SIZE_Y];
    uint32_t nb_excluded_positions = 0;

    city.current_turn = 1;
    city.nb_citizens = INIT_NB_DOCTOR + INIT_NB_FIREFIGHTER + INIT_NB_JOURNALIST + INIT_NB_ORDINARY;

    city_info.nb_burnt_bodies = 0;
    city_info.nb_dead_citizens = 0;
    city_info.nb_healthy_citizens = city.nb_citizens;
    city_info.nb_sick_citizens = 0;
    city.info.average_contamination_level = 0.0;
    city.info = city_info;

    position_t hospital_position = HOSPITAL_POSITION;
    city.squares[hospital_position.y][hospital_position.x] = init_square(SQUARE_HOSPITAL,
                                                                        0.0,
                                                                        hospital_position.x, 
                                                                        hospital_position.y);
    
    excluded_positions[nb_excluded_positions] = hospital_position;
    nb_excluded_positions++;

    position_t fire_station1_position = FIRE_STATION_1_POSITION; 
    position_t fire_station2_position = FIRE_STATION_2_POSITION; 

    city.squares[fire_station1_position.y][fire_station1_position.x] = init_square(SQUARE_FIRE_STATION,
                                                                        0.0,
                                                                        fire_station1_position.x, 
                                                                        fire_station1_position.y);

    city.squares[fire_station2_position.y][fire_station2_position.x] = init_square(SQUARE_FIRE_STATION,
                                                                        0.0,
                                                                        fire_station2_position.x, 
                                                                        fire_station2_position.y);


    excluded_positions[nb_excluded_positions] = fire_station1_position;
    nb_excluded_positions++;

    excluded_positions[nb_excluded_positions] = fire_station2_position;
    nb_excluded_positions++;

    for(uint32_t i = 0; i < CITY_NB_HOUSE; ++i) {
        uint16_t x, y;
        generate_random_pair_excluding(excluded_positions, nb_excluded_positions, CITY_SIZE_X, &x, &y);
        position_t tmp_position;
        tmp_position.x = x;
        tmp_position.y = y;
        excluded_positions[nb_excluded_positions] = tmp_position;
        nb_excluded_positions++;
        city.squares[y][x] = init_square(SQUARE_HOUSE, 0.0, x, y);
    }

    int nb_already_added_empty_land = 0;
    
    int nb_infected_empty_land = 0;
    int infected_empty_land[INIT_EMPTY_LAND_CONTAMINATION_RATE];
    while (nb_infected_empty_land < INIT_EMPTY_LAND_CONTAMINATION_RATE) {
        int index = rand() % CITY_NB_EMPTY_LAND;
        if(!is_in_tab(index, infected_empty_land, nb_infected_empty_land)) {
            infected_empty_land[nb_infected_empty_land] = index;
            nb_infected_empty_land++;
        }
    }

    for(uint32_t i = 0; i < CITY_SIZE_Y; ++i) {
        for(uint32_t j = 0; j < CITY_SIZE_X; ++j) {
            int is_excluded = 0;
            for (uint32_t k = 0; k < nb_excluded_positions; ++k) {
                if (j == excluded_positions[k].x && i == excluded_positions[k].y) {
                    is_excluded = 1; 
                    break;
                }
            }
            if(!is_excluded) {
                double contamination_level = 0.0;
                if(is_in_tab(nb_already_added_empty_land, infected_empty_land, INIT_EMPTY_LAND_CONTAMINATION_RATE)) {
                    contamination_level = generate_random_between(0.2, 0.4);
                }

                city.squares[i][j] = init_square(SQUARE_EMPTY_LAND, contamination_level, j, i);
                nb_already_added_empty_land++;
            }
        }
    }

    uint32_t nb_generated_citizens = 0;

    citizen_t doctor = create_citizen(nb_generated_citizens, DOCTOR, hospital_position.x, hospital_position.y, SQUARE_HOSPITAL);
    city.citizens[nb_generated_citizens] = doctor;
    city.squares[hospital_position.y][hospital_position.x].current_nb_citizens++;
    nb_generated_citizens++;

    citizen_t fireman1 = create_citizen(nb_generated_citizens, FIREFIGHTER, fire_station1_position.x, fire_station1_position.y, SQUARE_FIRE_STATION);
    city.citizens[nb_generated_citizens] = fireman1;
    city.squares[fire_station1_position.y][fire_station1_position.x].current_nb_citizens++;
    nb_generated_citizens++;

    citizen_t fireman2 = create_citizen(nb_generated_citizens, FIREFIGHTER, fire_station2_position.x, fire_station2_position.y, SQUARE_FIRE_STATION);
    city.citizens[nb_generated_citizens] = fireman2;
    city.squares[fire_station2_position.y][fire_station2_position.x].current_nb_citizens++;
    nb_generated_citizens++;

    for(uint32_t i = 0; i < INIT_NB_JOURNALIST; ++i) {
        uint16_t x, y;
        get_random_square_position(&city, CITY_SIZE_X, &x, &y);

        square_t tmp_square = city.squares[y][x];
        citizen_t journalist = create_citizen(nb_generated_citizens, JOURNALIST, 
                                                                     tmp_square.position.x,
                                                                     tmp_square.position.y,
                                                                     tmp_square.type);
        city.citizens[nb_generated_citizens] = journalist;
        city.squares[y][x].current_nb_citizens++;
        nb_generated_citizens++;
    }

    for(uint32_t i = 0; i < INIT_NB_DOCTOR - 1; ++i) {
        uint16_t x, y;
        get_random_square_position(&city, CITY_SIZE_X, &x, &y);

        square_t tmp_square = city.squares[y][x];
        citizen_t tmp_doctor = create_citizen(nb_generated_citizens, DOCTOR, 
                                                                     tmp_square.position.x,
                                                                     tmp_square.position.y,
                                                                     tmp_square.type);
        city.citizens[nb_generated_citizens] = tmp_doctor;
        city.squares[y][x].current_nb_citizens++;
        nb_generated_citizens++;
    }

    for(uint32_t i = 0; i < INIT_NB_FIREFIGHTER - 2; ++i) {
        uint16_t x, y;
        get_random_square_position(&city, CITY_SIZE_X, &x, &y);

        square_t tmp_square = city.squares[y][x];
        citizen_t tmp_fireman = create_citizen(nb_generated_citizens, FIREFIGHTER, 
                                                                     tmp_square.position.x,
                                                                     tmp_square.position.y,
                                                                     tmp_square.type);
        city.citizens[nb_generated_citizens] = tmp_fireman;
        city.squares[y][x].current_nb_citizens++;
        nb_generated_citizens++;
    }

    for(uint32_t i = 0; i < INIT_NB_ORDINARY; ++i) {
        uint16_t x, y;
        get_random_square_position(&city, CITY_SIZE_X, &x, &y);

        square_t tmp_square = city.squares[y][x];
        citizen_t tmp_ordinary = create_citizen(nb_generated_citizens, ORDINARY, 
                                                                     tmp_square.position.x,
                                                                     tmp_square.position.y,
                                                                     tmp_square.type);
        city.citizens[nb_generated_citizens] = tmp_ordinary;
        city.squares[y][x].current_nb_citizens++;
        nb_generated_citizens++;
    }

    return city;
}

void display_city(FILE* stream, const city_t* city) {
    if(!city || !stream) return;

    fprintf(stream, "{\n");
    fprintf(stream, "  \"info\": {\n");
    fprintf(stream, "    \"nb_healthy_citizens\": %u,\n", city->info.nb_healthy_citizens);
    fprintf(stream, "    \"average_contamination_level\": %.2f,\n", city->info.average_contamination_level);
    fprintf(stream, "    \"nb_sick_citizens\": %u,\n", city->info.nb_sick_citizens);
    fprintf(stream, "    \"nb_dead_citizens\": %u,\n", city->info.nb_dead_citizens);
    fprintf(stream, "    \"nb_burnt_bodies\": %u\n", city->info.nb_burnt_bodies);
    fprintf(stream, "  },\n");
    fprintf(stream, "  \"nb_citizens\": %u,\n", city->nb_citizens);
    fprintf(stream, "  \"current_turn\": %u,\n", city->current_turn);

    fprintf(stream, "  \"squares\": {\n");
    for(uint32_t i = 0; i < CITY_SIZE_X * CITY_SIZE_Y - 1; ++i) {
        fprintf(stream, "    \"%d\": ", i);
        display_square(stream, &city->squares[i / CITY_SIZE_Y][i % CITY_SIZE_Y]);
        fprintf(stream, ",\n");
    }
    uint32_t lastI = CITY_SIZE_X * CITY_SIZE_Y - 1;
    fprintf(stream, "    \"%d\": ", lastI);
    display_square(stream, &city->squares[lastI / CITY_SIZE_Y][lastI % CITY_SIZE_Y]);
    fprintf(stream, "\n");
    fprintf(stream, "  },\n");

    fprintf(stream, "  \"citizens\": {\n");
    for(uint32_t i = 0; i < city->nb_citizens - 1; ++i) {
        citizen_t citizen = city->citizens[i];
        fprintf(stream, "    \"%d\": ", citizen.id);
        display_citizen(stream, &citizen);
        fprintf(stream, ",\n");
    }
    lastI = city->nb_citizens - 1;
    citizen_t citizen = city->citizens[lastI];
    fprintf(stream, "    \"%d\": ", citizen.id);
    display_citizen(stream, &citizen);
    fprintf(stream, "\n");
    fprintf(stream, "  }\n");

    fprintf(stream, "}\n");
}

static bool is_valid_position(int x, int y) {
    return x >= 0 && x < CITY_SIZE_X && y >= 0 && y < CITY_SIZE_Y;
}

static double get_augmentation_by_citizen(const citizen_t* citizen, const square_t* square) {
    if (square->type == SQUARE_FIRE_STATION) return 0.0;
    if (square->type == SQUARE_HOSPITAL) return 0.25 * (citizen->contamination_level * 0.01);
    return (citizen->contamination_level * 0.01);
}

static bool fire_station_contains_firefighter(const square_t* square, const city_t* city) {

    for(uint32_t i = 0; i < city->nb_citizens; i++) {
        citizen_t citizen = city->citizens[i];
        if(citizen.type == FIREFIGHTER && citizen.current_postion.x == square->position.x && citizen.current_postion.y == square->position.y && citizen.is_alive) {
            return true;
        }
    }

    return false;
}

static bool can_citizen_enter_square(const citizen_t* citizen, const square_t* square, const city_t* city) {
    if (square->max_capacity <= square->current_nb_citizens) return false;
    
    switch (square->type) {
        case SQUARE_HOSPITAL :
            return citizen->is_sick || citizen->type == DOCTOR || citizen->type == FIREFIGHTER;
        
        case SQUARE_FIRE_STATION :
            return citizen->type == FIREFIGHTER || fire_station_contains_firefighter(square, city);
        
        default :
            return true;
    }
}

static position_t choose_random_valid_neighbour(const citizen_t* citizen, const square_t* square, const city_t* city) {
    int x, y;
    int dx[8] = {0, 0, 1, -1, 1, 1, -1, -1};
    int dy[8] = {1, -1, 0, 0, -1, 1, -1, 1};
    uint32_t nb_valid_positions = 0;
    position_t valid_positions[8];
     
    for(uint32_t i = 0; i < 8; i++) {
        x = square->position.x + dx[i];
        y = square->position.y + dy[i];
        
        if(is_valid_position(x, y)) {
            if(can_citizen_enter_square(citizen, &city->squares[y][x], city)) {
                position_t tmp_position;
                tmp_position.x = x;
                tmp_position.y = y;

                valid_positions[nb_valid_positions] = tmp_position;
                nb_valid_positions++;
            }
        }
    }

    if (nb_valid_positions == 0) return citizen->current_postion;

    int random_index = rand() % nb_valid_positions;
    return valid_positions[random_index];
}

static void get_citizens_in_same_square(const square_t* square, city_t* city, citizen_t* tab[], uint32_t* size) {
    *size = 0;

    for(uint32_t i = 0; i < city->nb_citizens; i++) {
        citizen_t citizen = city->citizens[i];
        if(citizen.current_postion.x == square->position.x && citizen.current_postion.y == square->position.y) {
            tab[*size] = &city->citizens[i];
            *size = *size + 1;
        }
    }
}

static double get_sprayer_level_to_use(double contamination_level, double sprayer_level) {
    double needed_sprayer = contamination_level * 100.0;

    if (sprayer_level >= 20) {
        return (contamination_level >= 0.2) ? 20 : needed_sprayer;
    } else {
        return (needed_sprayer <= sprayer_level) ? needed_sprayer : sprayer_level;
    }
}

static void handle_citizen_role(uint32_t citizen_id, city_t* city) {
    citizen_t* citizen = &city->citizens[citizen_id];
    if(citizen->type == JOURNALIST || citizen->type == ORDINARY || !citizen->is_alive || citizen->is_burnt) return;
    square_t* current_square = &city->squares[citizen->current_postion.y][citizen->current_postion.x];

    citizen_t *citizens_in_same_square[SQUARE_MAX_CAPACITY];
    uint32_t nb_citizens_in_same_square;
    get_citizens_in_same_square(current_square, city, citizens_in_same_square, &nb_citizens_in_same_square);

    if(citizen->type == FIREFIGHTER) {
        if(citizen->is_sick) return;

        if(current_square->type == SQUARE_FIRE_STATION) {
            citizen->extra.fireman.sprayer_level = MAX_SPRAYER_LEVEL;
        }

        bool burnt = false;
        for(uint32_t i = 0; i < nb_citizens_in_same_square; i++) {
            if(!citizens_in_same_square[i]->is_alive && !citizens_in_same_square[i]->is_burnt) {
                citizens_in_same_square[i]->is_burnt = true;
                citizens_in_same_square[i]->current_postion.y = -1;
                current_square->current_nb_citizens--;
                burnt = true;
            }
        }
        if(burnt) return;

        double sprayer_level_to_use = citizen->extra.fireman.sprayer_level * 0.1;
        for(uint32_t i = 0; i < nb_citizens_in_same_square; i++) {
            if(!citizens_in_same_square[i]->is_alive) {
                continue;
            }

            double citizen_contamination_level = citizens_in_same_square[i]->contamination_level;
            
            if(sprayer_level_to_use <= 0) {
                break;
            }
            double tmp = get_sprayer_level_to_use(citizen_contamination_level, sprayer_level_to_use);
            citizens_in_same_square[i]->contamination_level -= (tmp / 100.0);
            sprayer_level_to_use -= tmp;
            citizen->extra.fireman.sprayer_level -= tmp;
        }

        if(sprayer_level_to_use > 0) {
            double tmp = get_sprayer_level_to_use(current_square->contamination_level, sprayer_level_to_use);
            current_square->contamination_level -= (tmp / 100.0);
            sprayer_level_to_use -= tmp;
            citizen->extra.fireman.sprayer_level -= tmp;
        }
        return;
    }

    if(citizen->type == DOCTOR) {
        if(current_square->type == SQUARE_HOSPITAL) {
            citizen->extra.doctor.medkit_count += INIT_NB_MEDKIT * 2;
        }

        if(citizen->is_sick) {
            if(citizen->nb_sick_day < 10 && (citizen->extra.doctor.medkit_count > 0 || current_square->type == SQUARE_HOSPITAL)) {
                if(current_square->type != SQUARE_HOSPITAL) {
                    citizen->extra.doctor.medkit_count--;
                }
                citizen->is_sick = false;
                citizen->nb_sick_day = 0;
            }
            return;
        }

        if(citizen->extra.doctor.medkit_count > 0 || current_square->type == SQUARE_HOSPITAL) {
            
            double max_contamination_level = 0.0;
            uint32_t max_index = 0;
            
            for(uint32_t i = 0; i < nb_citizens_in_same_square; i++) {
                if(citizens_in_same_square[i]->contamination_level > max_contamination_level && citizens_in_same_square[i]->is_sick && citizens_in_same_square[i]->is_alive) {
                    max_contamination_level = citizens_in_same_square[i]->contamination_level;
                    max_index = i;
                }
            }

            if(citizens_in_same_square[max_index]->is_sick) {
                if (current_square->type != SQUARE_HOSPITAL) {
                    citizen->extra.doctor.medkit_count--;
                }
                citizens_in_same_square[max_index]->is_sick = false;
                citizens_in_same_square[max_index]->nb_sick_day = 0;
            }
        }
    } 
}

void move(uint32_t citizen_id, city_t* city) {
    citizen_t* citizen = &city->citizens[citizen_id];
    square_t* current_square = &city->squares[citizen->current_postion.y][citizen->current_postion.x];

    if(citizen->is_burnt) return;

    if(!citizen->is_alive) {
        citizen->contamination_level += (0.05 * citizen->contamination_level);
        current_square->contamination_level += get_augmentation_by_citizen(citizen, current_square);
        return;
    }

    double reduction_factor = 1.0;
    if(citizen->type == FIREFIGHTER) {
        reduction_factor = FIRE_FIGHTER_REDUCTION_FACTOR;
    }

    if ((rand() % 100) < PROBABILITY_TO_STAY) {
        citizen->contamination_level += (0.05 * current_square->contamination_level) * reduction_factor;
        current_square->contamination_level += get_augmentation_by_citizen(citizen, current_square);
    } else {
        position_t new_position = choose_random_valid_neighbour(citizen, current_square, city);
        square_t* new_square = &city->squares[new_position.y][new_position.x];
        citizen->current_postion.x = new_position.x;
        citizen->current_postion.y = new_position.y;

        new_square->current_nb_citizens++;
        current_square->current_nb_citizens--;

        citizen->contamination_level += (0.02 * new_square->contamination_level) * reduction_factor;
        new_square->contamination_level += get_augmentation_by_citizen(citizen, new_square);
    }

    if(citizen->type == DOCTOR || citizen->type == FIREFIGHTER) {
        handle_citizen_role(citizen_id, city);
    }
}

static double generate_random_double() {
    return ((double)rand() / (double)RAND_MAX);
}

static bool square_contains_doctor(const square_t* square, const city_t* city) {

    for(uint32_t i = 0; i < city->nb_citizens; i++) {
        citizen_t citizen = city->citizens[i];
        if(citizen.type == DOCTOR && citizen.current_postion.x == square->position.x && citizen.current_postion.y == square->position.y && citizen.is_alive) {
            return true;
        }
    }

    return false;
}

static void get_empty_land_neighbour(const square_t* square, city_t* city, square_t* tab[], uint32_t* size) {
    *size = 0;

    int x, y;
    int dx[8] = {0, 0, 1, -1, 1, 1, -1, -1};
    int dy[8] = {1, -1, 0, 0, -1, 1, -1, 1};
     
    for(uint32_t i = 0; i < 8; i++) {
        x = square->position.x + dx[i];
        y = square->position.y + dy[i];
        
        if(is_valid_position(x, y)) {
            if(city->squares[y][x].type == SQUARE_EMPTY_LAND) {
                tab[*size] = &city->squares[y][x];
                *size = *size + 1;
            }
        }
    }
}

static void handle_contamination_spread(citizen_t* citizen, square_t* square, city_t* city) {
    
    if(citizen->is_burnt || !citizen->is_sick) return;

    if ((rand() % 100) < INFECTION_PROBABILITY) {
        citizen_t* citizens_in_same_square[SQUARE_MAX_CAPACITY];
        uint32_t nb_citizens_in_same_square;
        get_citizens_in_same_square(square, city, citizens_in_same_square, &nb_citizens_in_same_square);

        for(uint32_t i = 0; i < nb_citizens_in_same_square; i++) {
            double factor = 0.01;
            if(citizens_in_same_square[i]->type == FIREFIGHTER) {
                if((rand() % 100) < FIRE_FIGHTER_PROTECTION_PROBABILITY) {
                    factor = 0;
                }
            }
            
            citizens_in_same_square[i]->contamination_level += factor;
            if(factor == 0.01) {
                if(!citizens_in_same_square[i]->is_sick) {
                    citizens_in_same_square[i]->is_sick = true;
                    citizens_in_same_square[i]->nb_sick_day = 1;
                }
            }
        }

        if(square->type == SQUARE_EMPTY_LAND) {
            if((rand() % 100) < INFECTION_PROBABILITY_EMPTY_LAND) {
                square_t* empty_land_neighbour[8];
                uint32_t nb_empty_land_neighbour;
                get_empty_land_neighbour(square, city, empty_land_neighbour, &nb_empty_land_neighbour);
                for(uint32_t i = 0; i < nb_empty_land_neighbour; i++) {

                    citizen_t *citizens_in_same_square[SQUARE_MAX_CAPACITY];
                    uint32_t nb_citizens_in_same_square;
                    get_citizens_in_same_square(empty_land_neighbour[i], city, citizens_in_same_square, &nb_citizens_in_same_square);

                    for (uint32_t j = 0; j < nb_citizens_in_same_square; j++)
                    {
                        double factor = 0.01;
                        if (citizens_in_same_square[j]->type == FIREFIGHTER)
                        {
                            if ((rand() % 100) < FIRE_FIGHTER_PROTECTION_PROBABILITY)
                            {
                                factor = 0;
                            }
                        }
                        citizens_in_same_square[j]->contamination_level += factor;
                        if (factor == 0.01)
                        {
                            if (!citizens_in_same_square[j]->is_sick)
                            {
                                citizens_in_same_square[j]->is_sick = true;
                                citizens_in_same_square[j]->nb_sick_day = 1;
                            }
                        }
                    }
                }
            }
        }
    }
}

void manage_citizen_health(uint32_t citizen_id, city_t* city) {
    citizen_t* citizen = &city->citizens[citizen_id];
    square_t* current_square = &city->squares[citizen->current_postion.y][citizen->current_postion.x];

    if(citizen->is_burnt) return;

    if(!citizen->is_alive) {
        handle_contamination_spread(citizen, current_square, city);
        return;
    }

    if(citizen->is_sick) {
        if (citizen->nb_sick_day > THRESHOLD_DAY) {
            double death_probability = DEATH_PROBABILITY;
            
            if(current_square->type == SQUARE_HOSPITAL) {
                death_probability = death_probability / 4.0;
            } else if(square_contains_doctor(current_square, city)) {
                death_probability = death_probability / 2.0;
            } 

            if(generate_random_double() < death_probability) {
                citizen->is_alive = false;
            }
        }
        handle_contamination_spread(citizen, current_square, city);
        citizen->nb_sick_day++;
        return;
    }

    if (generate_random_double() < citizen->contamination_level) {
        citizen->is_sick = true;
        citizen->nb_sick_day = 1;
    }
}

info_t journalist_count_stat(city_t* city) {

    info_t stats;
    stats.average_contamination_level = 0.0;
    stats.nb_burnt_bodies = 0;
    stats.nb_dead_citizens = 0;
    stats.nb_healthy_citizens = 0;
    stats.nb_sick_citizens = 0;

    for(uint32_t i = 0; i < city->nb_citizens; i++) {
        citizen_t* citizen = &city->citizens[i];

        if(citizen->is_alive && !citizen->is_burnt && !citizen->is_sick) {
            stats.nb_healthy_citizens++;
        }

        if(!citizen->is_burnt) {
            stats.average_contamination_level += citizen->contamination_level;
        }

        if(citizen->is_alive && citizen->is_sick) {
            stats.nb_sick_citizens++;
        }    
        
        if(!citizen->is_alive || citizen->is_burnt) {
            stats.nb_dead_citizens++;
        }    
        
        if(citizen->is_burnt) {
            stats.nb_burnt_bodies++;
        }
    }

    double nb_not_burnt = (double)(city->nb_citizens - stats.nb_burnt_bodies);
    if(nb_not_burnt <= 0) {
        stats.average_contamination_level = 0.0;
    } else {
        stats.average_contamination_level = stats.average_contamination_level / nb_not_burnt;
    }

    return stats;
}

void handle_square_properties(uint16_t square_x, uint16_t square_y, city_t* city) {
    square_t* square = &city->squares[square_y][square_x];

    if(square->type == SQUARE_EMPTY_LAND) {
        square_t* empty_land_neighbour[8];
        uint32_t nb_empty_land_neighbour;
        get_empty_land_neighbour(square, city, empty_land_neighbour, &nb_empty_land_neighbour);

        for(uint32_t i = 0; i < nb_empty_land_neighbour; i++) {
            square_t* neighbour = empty_land_neighbour[i];
            if(square->contamination_level > neighbour->contamination_level) {
                int dx = ((int)square->position.x - (int)neighbour->position.x);
                int dy = ((int)square->position.y - (int)neighbour->position.y);
                int augmentation_probability = PROBABILITY_OTHERS;

                if((dx == 1 && dy == 0) || (dx == 1 && dy == 1)) {
                    augmentation_probability = PROBABILITY_EAST;
                } else if(dx == 1 && dy == -1) {
                    augmentation_probability = PROBABILITY_NORTH_EAST;
                } else if(dy == 1 || dy == -1) {
                    augmentation_probability = PROBABILITY_NORTH;
                }

                if((rand() % 100) < augmentation_probability) {
                    double diff_contamination_level = square->contamination_level - neighbour->contamination_level;
                    double factor = 0.01 + ((double)rand() / RAND_MAX) * (0.2 - 0.01);
                    neighbour->contamination_level += diff_contamination_level * factor;
                    if(neighbour->contamination_level > 1.0) {
                        neighbour->contamination_level = 1.0;
                    }
                }
            }
        }
    }

    if(square->type == SQUARE_HOSPITAL) {
        citizen_t *citizens_in_same_square[SQUARE_MAX_CAPACITY];
        uint32_t nb_citizens_in_same_square;
        get_citizens_in_same_square(square, city, citizens_in_same_square, &nb_citizens_in_same_square);

        for(uint32_t i = 0; i < nb_citizens_in_same_square; i++) {
            citizen_t* citizen = citizens_in_same_square[i];
            if(citizen->is_sick && citizen->is_alive) {
                if((citizen->contamination_level - 0.1) > square->contamination_level) {
                    citizen->contamination_level -= 0.1;     
                    if(citizen->contamination_level < 0) {
                        citizen->contamination_level = 0;
                    }
                }
                
            }
        }
    }

    if(square->type == SQUARE_FIRE_STATION) {
        citizen_t *citizens_in_same_square[SQUARE_MAX_CAPACITY];
        uint32_t nb_citizens_in_same_square;
        get_citizens_in_same_square(square, city, citizens_in_same_square, &nb_citizens_in_same_square);

        for(uint32_t i = 0; i < nb_citizens_in_same_square; i++) {
            citizen_t* citizen = citizens_in_same_square[i];
            if(citizen->is_alive) {
                citizen->contamination_level -= 0.2;     
                if(citizen->contamination_level < 0) {
                    citizen->contamination_level = 0;
                }
            }
        }
    }

    if(square->contamination_level > 1.0) {
        square->contamination_level = 1.0;
    } else if(square->contamination_level < 0.0) {
        square->contamination_level = 0.0;
    }
}

city_t* get_city_from_shm(int* shm_fd) {
    *shm_fd = shm_open(SHM_NAME, O_RDWR, 0666);
    if (*shm_fd == -1) {
        perror("shm_open");
        exit(EXIT_FAILURE);
    }

    city_t *city = mmap(NULL, SHM_SIZE, PROT_READ | PROT_WRITE, MAP_SHARED, *shm_fd, 0);
    if (city == MAP_FAILED) {
        perror("mmap");
        close(*shm_fd);
        exit(EXIT_FAILURE);
    }

    return city;
}

void close_shm_segment(city_t* city, int shm_fd) {
    if (munmap(city, SHM_SIZE) == -1) {
        perror("munmap");
        exit(EXIT_FAILURE);
    }

    if (close(shm_fd) == -1) {
        perror("close");
        exit(EXIT_FAILURE);
    }
}