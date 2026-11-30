#ifndef HT_H
#define HT_H

typedef struct ht_s ht_t;

/**
 * Create a new hash table with n buckets. If the number of buckets is 0 or
 * it cannot allocate memory, it returns NULL. The caller owns the table and
 * assumes the responsibility of cleaning up with ht_destroy.
 *
 * @param num_buckets The number of buckets to create in the table.
 *
 * @return A pointer to the new hash table.
 */
ht_t *ht_create(size_t num_buckets);

/**
 * Destroy a given hash table, and all of its buckets. If table is NULL, no
 * action is taken.
 *
 * @param table The table to destroy.
 */
void ht_destroy(ht_t *table);

#endif
