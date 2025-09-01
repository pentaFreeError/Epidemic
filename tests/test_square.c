#include "square.h"
#include <stdio.h>
#include <assert.h>
#include <string.h>

static void test_init_square() {
    square_t hospital_square = init_square(SQUARE_HOSPITAL, 0.5, 10, 20);
    assert(hospital_square.type == SQUARE_HOSPITAL);
    assert(hospital_square.contamination_level == 0.0); 
    assert(hospital_square.position.x == 10);
    assert(hospital_square.position.y == 20);
    assert(hospital_square.current_nb_citizens == 0);
    assert(hospital_square.max_capacity == SQUARE_HOSPITAL_MAX_CAPACITY);

    square_t empty_land_square = init_square(SQUARE_EMPTY_LAND, 0.3, 15, 25);
    assert(empty_land_square.type == SQUARE_EMPTY_LAND);
    assert(empty_land_square.contamination_level == 0.3);
    assert(empty_land_square.position.x == 15);
    assert(empty_land_square.position.y == 25);
    assert(empty_land_square.current_nb_citizens == 0);
    assert(empty_land_square.max_capacity == SQUARE_EMPTY_LAND_MAX_CAPACITY);

    printf("test_init_square() passed! \n");
}

static void test_get_max_capacity() {
    assert(get_max_capacity(SQUARE_EMPTY_LAND) == SQUARE_EMPTY_LAND_MAX_CAPACITY);
    assert(get_max_capacity(SQUARE_FIRE_STATION) == SQUARE_FIRE_STATION_MAX_CAPACITY);
    assert(get_max_capacity(SQUARE_HOSPITAL) == SQUARE_HOSPITAL_MAX_CAPACITY);
    assert(get_max_capacity(SQUARE_HOUSE) == SQUARE_HOUSE_MAX_CAPACITY);

    printf("test_get_max_capacity() passed! \n");
}

static void test_display_square() {
    FILE *stream = tmpfile();
    char buffer[1024];

    square_t hospital_square = init_square(SQUARE_HOSPITAL, 0.5, 10, 20);
    display_square(stream, &hospital_square);
    rewind(stream);
    fread(buffer, sizeof(char), sizeof(buffer), stream);
    assert(strstr(buffer, "\"type\": \"Hospital\""));
    assert(strstr(buffer, "\"contamination_level\": 0.00"));
    assert(strstr(buffer, "\"x\": 10"));
    assert(strstr(buffer, "\"y\": 20"));
    assert(strstr(buffer, "\"max_capacity\":"));
    assert(strstr(buffer, "\"current_nb_citizens\": 0"));

    fclose(stream);

    printf("test_display_square() passed!\n\n");
}