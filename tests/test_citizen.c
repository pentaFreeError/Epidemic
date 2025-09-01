#include "citizen.h"
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <assert.h>

static void test_create_citizen(void) {
    citizen_t doc = create_citizen(100, DOCTOR, 3, 4, SQUARE_HOSPITAL);
    assert(doc.id == 100);
    assert(doc.type == DOCTOR);
    assert(doc.is_alive == true);
    assert(doc.is_sick == false);
    assert(doc.current_postion.x == 3);
    assert(doc.current_postion.y == 4);
    assert(doc.extra.doctor.medkit_count == INIT_NB_MEDKIT * 2);

    doc = create_citizen(102, DOCTOR, 3, 4, SQUARE_EMPTY_LAND);
    assert(doc.id == 102);
    assert(doc.type == DOCTOR);
    assert(doc.is_alive == true);
    assert(doc.is_sick == false);
    assert(doc.current_postion.x == 3);
    assert(doc.current_postion.y == 4);
    assert(doc.extra.doctor.medkit_count == INIT_NB_MEDKIT);

    citizen_t fireman = create_citizen(200, FIREFIGHTER, 0, 0, SQUARE_EMPTY_LAND);
    assert(fireman.id == 200);
    assert(fireman.type == FIREFIGHTER);
    assert(fireman.extra.fireman.sprayer_level == (MAX_SPRAYER_LEVEL / 2.0));


    fireman = create_citizen(202, FIREFIGHTER, 0, 0, SQUARE_FIRE_STATION);
    assert(fireman.id == 202);
    assert(fireman.type == FIREFIGHTER);
    assert(fireman.extra.fireman.sprayer_level == MAX_SPRAYER_LEVEL);
    

    citizen_t ordinary = create_citizen(300, ORDINARY, 1, 1, SQUARE_HOSPITAL);
    assert(ordinary.id == 300);
    assert(ordinary.type == ORDINARY);

    printf("test_create_citizen() passed!\n");
}

static void test_equals(void) {
    citizen_t c1 = create_citizen(123, DOCTOR, 5, 5, SQUARE_HOSPITAL);
    citizen_t c2 = c1; 
    assert(equals(&c1, &c2) == true);

    c2.id = 9999;
    assert(equals(&c1, &c2) == false);

    c2.id = 123; 
    c2.current_postion.x = 10;
    assert(equals(&c1, &c2) == false);

    printf("test_equals() passed!\n");
}

static void test_get_role_name(void) {
    assert(strcmp(get_role_name(ORDINARY), "ORDINARY") == 0);
    assert(strcmp(get_role_name(DOCTOR), "DOCTOR") == 0);
    assert(strcmp(get_role_name(FIREFIGHTER), "FIREFIGHTER") == 0);
    assert(strcmp(get_role_name(JOURNALIST), "JOURNALIST") == 0);
    assert(strcmp(get_role_name(9999), "UNKNOWN") == 0);

    printf("test_get_role_name() passed!\n\n");
}