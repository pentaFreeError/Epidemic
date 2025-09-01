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
 * @file square.c
 *
 * @brief Implementation of functions for managing squares in the simulation.
 *
 * @author Kalash Abdulaziz
 * @version 1.0
 * @date 2025
 */

#include "square.h"
#include <stdio.h>

square_t init_square(squareType st, double contamination_level, uint16_t posx, uint16_t posy) {
    square_t square;
    position_t position;
    position.x = posx;
    position.y = posy;

    square.type = st;
    square.position = position;
    square.contamination_level = contamination_level;
    square.current_nb_citizens = 0;
    square.max_capacity = get_max_capacity(square.type);
    
    if(square.type != SQUARE_EMPTY_LAND) 
        square.contamination_level = 0.0;

    return square;
}

uint32_t get_max_capacity(squareType st) {
    switch (st) {
        case SQUARE_EMPTY_LAND :
            return SQUARE_EMPTY_LAND_MAX_CAPACITY;
    
        case SQUARE_FIRE_STATION :
            return SQUARE_FIRE_STATION_MAX_CAPACITY;

        case SQUARE_HOSPITAL :
            return SQUARE_HOSPITAL_MAX_CAPACITY;
        
        case SQUARE_HOUSE :
            return SQUARE_HOUSE_MAX_CAPACITY;
    }
    return -1;
}

void display_square(FILE* stream, const square_t* s) {
    if (!s || !stream) return;

    const char* square_type_str;
    switch (s->type) {
        case SQUARE_HOSPITAL:      square_type_str = "Hospital"; break;
        case SQUARE_FIRE_STATION:  square_type_str = "FireStation"; break;
        case SQUARE_HOUSE:         square_type_str = "House"; break;
        case SQUARE_EMPTY_LAND:    square_type_str = "EmptyLand"; break;
        default:                   square_type_str = "Unknown"; break;
    }

    fprintf(stream, "{\n");
    fprintf(stream, "      \"type\": \"%s\",\n", square_type_str);
    fprintf(stream, "      \"contamination_level\": %.2f,\n", s->contamination_level);
    fprintf(stream, "      \"position\": {\n");
    fprintf(stream, "        \"x\": %d,\n", s->position.x);
    fprintf(stream, "        \"y\": %d\n", s->position.y);
    fprintf(stream, "      },\n");  
    fprintf(stream, "      \"max_capacity\": %u,\n", s->max_capacity);
    fprintf(stream, "      \"current_nb_citizens\": %u\n", s->current_nb_citizens);
    fprintf(stream, "    }");
}