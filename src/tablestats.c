/**
 * tablestats.c
 */

#include <stdio.h>

#include "include/ht.h"

int main(void) {
    ht_create(0);

    printf("if we made it this far, we created a hash table.\n");

    return 0;
}
