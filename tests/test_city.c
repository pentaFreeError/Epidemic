#include "city.h"
#include "square.h"
#include "citizen.h"
#include <stdio.h>
#include <assert.h>
#include <string.h>

static void test_create_simulation_city() {
    city_t city = create_simulation_city();

    assert(city.current_turn == 1);
    assert(city.nb_citizens == INIT_NB_DOCTOR + INIT_NB_FIREFIGHTER + INIT_NB_JOURNALIST + INIT_NB_ORDINARY);
    assert(city.info.nb_healthy_citizens == city.nb_citizens);
    assert(city.info.nb_sick_citizens == 0);
    assert(city.info.nb_dead_citizens == 0);
    assert(city.info.nb_burnt_bodies == 0);
    assert(city.info.average_contamination_level == 0.0);

    position_t hospital_position = HOSPITAL_POSITION;
    square_t hospital_square = city.squares[hospital_position.y][hospital_position.x];
    assert(hospital_square.type == SQUARE_HOSPITAL);
    assert(hospital_square.contamination_level == 0.0);
    assert(hospital_square.max_capacity == SQUARE_HOSPITAL_MAX_CAPACITY);

    position_t fire_station1_position = FIRE_STATION_1_POSITION;
    position_t fire_station2_position = FIRE_STATION_2_POSITION;
    square_t fire_station1_square = city.squares[fire_station1_position.y][fire_station1_position.x];
    square_t fire_station2_square = city.squares[fire_station2_position.y][fire_station2_position.x];
    assert(fire_station1_square.type == SQUARE_FIRE_STATION);
    assert(fire_station2_square.type == SQUARE_FIRE_STATION);

    uint32_t total_citizens = 0;

    citizen_t doctor = city.citizens[total_citizens++];
    assert(doctor.type == DOCTOR);
    assert(doctor.current_postion.x == hospital_position.x);
    assert(doctor.current_postion.y == hospital_position.y);
    assert(city.squares[hospital_position.y][hospital_position.x].current_nb_citizens >= 1);

    citizen_t firefighter1 = city.citizens[total_citizens++];
    assert(firefighter1.type == FIREFIGHTER);
    assert(firefighter1.current_postion.x == fire_station1_position.x);
    assert(firefighter1.current_postion.y == fire_station1_position.y);
    assert(city.squares[fire_station1_position.y][fire_station1_position.x].current_nb_citizens >= 1);

    citizen_t firefighter2 = city.citizens[total_citizens++];
    assert(firefighter2.type == FIREFIGHTER);
    assert(firefighter2.current_postion.x == fire_station2_position.x);
    assert(firefighter2.current_postion.y == fire_station2_position.y);
    assert(city.squares[fire_station2_position.y][fire_station2_position.x].current_nb_citizens >= 1);

    for (uint32_t i = 0; i < INIT_NB_JOURNALIST; ++i) {
        citizen_t journalist = city.citizens[total_citizens++];
        assert(journalist.type == JOURNALIST);
        square_t journalist_square = city.squares[journalist.current_postion.y][journalist.current_postion.x];
        assert(journalist_square.current_nb_citizens > 0);
    }

    for (uint32_t i = 0; i < INIT_NB_DOCTOR - 1; ++i) {
        citizen_t doctor = city.citizens[total_citizens++];
        assert(doctor.type == DOCTOR);
        square_t doctor_square = city.squares[doctor.current_postion.y][doctor.current_postion.x];
        assert(doctor_square.current_nb_citizens > 0);
    }

    for (uint32_t i = 0; i < INIT_NB_FIREFIGHTER - 2; ++i) {
        citizen_t firefighter = city.citizens[total_citizens++];
        assert(firefighter.type == FIREFIGHTER);
        square_t firefighter_square = city.squares[firefighter.current_postion.y][firefighter.current_postion.x];
        assert(firefighter_square.current_nb_citizens > 0);
    }

    for (uint32_t i = 0; i < INIT_NB_ORDINARY; ++i) {
        citizen_t ordinary = city.citizens[total_citizens++];
        assert(ordinary.type == ORDINARY);
        square_t ordinary_square = city.squares[ordinary.current_postion.y][ordinary.current_postion.x];
        assert(ordinary_square.current_nb_citizens > 0);
    }

    assert(total_citizens == city.nb_citizens);

    printf("test_create_simulation_city() passed!\n");
}