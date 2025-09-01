
#include "test_citizen.c"
#include "test_square.c"
#include "test_city.c"

#include <stdio.h>
#include <stdlib.h>


int main(void) {

    test_create_citizen();
    test_equals();
    test_get_role_name();

    test_init_square();
    test_get_max_capacity();
    test_display_square();

    test_create_simulation_city();

    printf("OK\n");

    return EXIT_SUCCESS;
}

