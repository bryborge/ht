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
	size_t num_keys;
	size_t num_buckets;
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

	table->num_buckets = num_buckets;
	table->num_keys = 0;

	return table;
}

int ht_insert(ht_t *table, int key) {
	if (table == NULL) return -1;

	/* the key is already in the bucket, so just increment and return */
	size_t i = (size_t)key % table->num_buckets;
	for (
		struct entry_s *entry = table->buckets[i];
		entry != NULL;
		entry = entry->next) {
			if (entry->key == key) {
				entry->count++;
				return 0;
			}
	}

	/* new key */
	struct entry_s *entry = malloc(sizeof *entry);
	if (entry == NULL) return -1;
	entry->key = key;
	entry->count = 1;
	entry->next = table->buckets[i];
	table->buckets[i] = entry;
	table->num_keys++;

	return 0;
}

void ht_destroy(ht_t *table) {
	if (table == NULL) return;

	/* free each bucket entry */
	for (size_t i = 0; i < table->num_buckets; i++) {
		struct entry_s *entry = table->buckets[i];
		while (entry != NULL) {
			struct entry_s *next = entry->next;
			free(entry);
			entry = next;
		}
	}

	free(table->buckets);
	free(table);
}

size_t ht_num_keys(const ht_t *table) {
	if (table == NULL) return 0;

	return table->num_keys;
}

size_t ht_count(const ht_t *table, int key) {
	if (table == NULL) return 0;

	/* the bucket index that the given key belongs to */
	size_t i = (size_t)key % table->num_buckets;
	for (
		const struct entry_s *entry = table->buckets[i];
		entry != NULL;
		entry = entry->next) {
			if (entry->key == key) return entry->count;
	}

	return 0;
}
