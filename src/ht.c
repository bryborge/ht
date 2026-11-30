/**
 * ht.c
 */

#include <stddef.h>
#include <stdlib.h>

#include "include/ht.h"

struct entry_s {
	int key;
	size_t count;
	struct entry_s *next;
};

struct ht_s {
	struct entry_s **buckets;
	size_t size;
	size_t bucket_count;
};

/* Public Functions -------------------------------------------------------- */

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

void ht_destroy(ht_t *table) {
	if (table == NULL) return;

	/* free each bucket entry */
	for (size_t i = 0; i < table->bucket_count; i++) {
		struct entry_s *bucket = table->buckets[i];
		while (bucket != NULL) {
			struct entry_s *next = bucket->next;
			free(bucket);
			bucket = next;
		}
	}

	free(table->buckets);
	free(table);
}
