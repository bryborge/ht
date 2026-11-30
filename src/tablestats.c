/**
 * tablestats.c
 */

#include <stdio.h>

#include "include/ht.h"

int main(void) {
    ht_t *table = ht_create(0);

    printf("if we made it this far, we created a hash table.\n");

    ht_destroy(table);

    printf("if we made it this far, we destroyed a hash table.\n");

    return 0;
}
