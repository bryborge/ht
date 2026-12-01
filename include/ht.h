#ifndef HT_H
#define HT_H

#include <stddef.h>

typedef struct ht_s ht_t;

/**
 * Create a new hash table with num_buckets. If the number of buckets is 0 or
 * it cannot allocate memory, it returns NULL. The caller owns the table and
 * assumes the responsibility of cleaning up with ht_destroy.
 *
 * @param num_buckets The number of buckets to create in the table.
 *
 * @return A pointer to the new hash table.
 */
ht_t *ht_create(size_t num_buckets);

/**
 * Insert a key into the appropriate bucket for a given hash table. If the key
 * is already in the bucket, its count goes up by 1. Otherwise, a new entry
 * in the bucket is created and the key is stored there. If the table is NULL
 * or it cannot allocate memory, the table is left unchanged and -1 is returned.
 *
 * @param table The table to insert into.
 * @param key The key to insert into the table.
 *
 * @return 0 on success, otherwise -1.
 */
int ht_insert(ht_t *table, int key);

/**
 * Destroy a given hash table, and all of its buckets. If table is NULL, no
 * action is taken.
 *
 * @param table The table to destroy.
 */
void ht_destroy(ht_t *table);

/**
 * The number of unique keys stored in the hash table. If table is NULL, 0 is
 * returned.
 *
 * @param table The hash table to count keys against.
 *
 * @return The number of unique keys in the hash table.
 */
size_t ht_num_keys(const ht_t *table);

/**
 * How many times a key was inserted into the hash table. If table is NULL or
 * the key was never added to the table, then 0 is returned.
 *
 * @param table The hash table.
 * @param key The key to find all instances of.
 *
 * @return The number of times the given key was inserted into the hash table.
 */
size_t ht_count(const ht_t *table, int key);

#endif
