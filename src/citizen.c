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
 * @file citizen.c
 *
 * @brief Implementation of functions for managing citizens in the simulation.
 *
 * @author Kalash Abdulaziz
 * @version 1.0
 * @date 2025
 */

#include "citizen.h"
#include "square.h"
#include "stdio.h"

citizen_t create_citizen(uint32_t id, role_t type, uint16_t posx, uint16_t posy, squareType startingSquareType) {
    citizen_t citizen;
    position_t position;
    position.x = posx;
    position.y = posy;

    citizen.is_alive = true;
    citizen.is_sick = false;
    citizen.is_burnt = false;
    citizen.nb_sick_day = 0;
    citizen.type = type;
    citizen.id = id;
    citizen.current_postion = position;
    citizen.contamination_level = 0.0;

    if(type == DOCTOR) {
        if(startingSquareType == SQUARE_HOSPITAL) 
            citizen.extra.doctor.medkit_count = INIT_NB_MEDKIT * 2;
        else
            citizen.extra.doctor.medkit_count = INIT_NB_MEDKIT;
    }

    if(type == FIREFIGHTER) {
        if(startingSquareType == SQUARE_FIRE_STATION)
            citizen.extra.fireman.sprayer_level = MAX_SPRAYER_LEVEL;
        else 
            citizen.extra.fireman.sprayer_level = MAX_SPRAYER_LEVEL / 2.0;
    }

    return citizen;
}

bool equals(const citizen_t* c1, const citizen_t* c2) {
    return c1->id == c2->id && 
           c1->is_alive == c2->is_alive && 
           c1->is_sick == c2->is_sick &&
           c1->contamination_level == c2->contamination_level &&
           c1->current_postion.x == c2->current_postion.x &&
           c1->current_postion.y == c2->current_postion.y;
}

const char* get_role_name(role_t r) {
    switch(r) {
        case ORDINARY:       return "ORDINARY";
        case DOCTOR:         return "DOCTOR";
        case FIREFIGHTER:    return "FIREFIGHTER";
        case JOURNALIST:     return "JOURNALIST";
        default:             return "UNKNOWN";
    }
}

void display_citizen(FILE* stream, const citizen_t* c1) {
    if (!c1 || !stream) return;

    fprintf(stream, "{\n");
    fprintf(stream, "      \"id\": %u,\n", c1->id);
    fprintf(stream, "      \"contamination_level\": %.2f,\n", c1->contamination_level);
    fprintf(stream, "      \"current_position\": {\n");
    fprintf(stream, "        \"x\": %d,\n", c1->current_postion.x);
    fprintf(stream, "        \"y\": %d\n", c1->current_postion.y);
    fprintf(stream, "      },\n");
    fprintf(stream, "      \"type\": \"%s\",\n", get_role_name(c1->type));
    fprintf(stream, "      \"nb_sick_day\": %u,\n", c1->nb_sick_day);
    fprintf(stream, "      \"is_alive\": %s,\n", c1->is_alive ? "true" : "false");
    fprintf(stream, "      \"is_sick\": %s,\n", c1->is_sick ? "true" : "false");
    fprintf(stream, "      \"is_burnt\": %s,\n", c1->is_burnt ? "true" : "false");
    
    fprintf(stream, "      \"extra\": {\n");
    switch(c1->type) {
        case DOCTOR:
            fprintf(stream, "        \"medkit_count\": %d\n", c1->extra.doctor.medkit_count);
            break;
        case FIREFIGHTER:
            fprintf(stream, "        \"sprayer_capacity\": %.2f\n", c1->extra.fireman.sprayer_level);
            break;
        default:
            fprintf(stream, "        \"unknown\": \"\"\n");
            break;
    }
    fprintf(stream, "      }\n");
    fprintf(stream, "    }");
}