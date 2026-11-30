/**
 * ht.c
 */

#include <stddef.h>
#include <stdlib.h>

#include "include/ht.h"

typedef struct entry_s {
	int key;
	size_t count;
	struct entry_t *next;
} entry_t;

struct ht {
	struct entry_t **buckets;
	size_t size;
	size_t bucket_count;
};

ht_t *ht_create(size_t num_buckets) {
	if (num_buckets == 0) return NULL;

	ht_t *table = malloc(sizeof *table);
	if (table == NULL) return NULL;

	/* initialize empty buckets */
	table->buckets = calloc(num_buckets, sizeof *table->buckets);
	if (table->buckets == NULL) {
		free(table);
		return NULL;
	}

	table->bucket_count = num_buckets;
	table->size = 0;

	return table;
}
