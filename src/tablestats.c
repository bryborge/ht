/**
 * tablestats.c
 */

#include <stdio.h>

#include "include/ht.h"

int main(void) {
    ht_t *table = ht_create(10);
    if (table == NULL) return -1;

    for (int i = 0; i < 10; i++) {
        ht_insert(table, i);
    }

    printf("key (1) added: %zu times\n", ht_count(table, 1));

    ht_insert(table, 1);

    printf("key (1) added: %zu times\n", ht_count(table, 1));
    printf("# of unique keys: %zu\n", ht_num_keys(table));

    ht_destroy(table);

    return 0;
}
