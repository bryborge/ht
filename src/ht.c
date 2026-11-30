#include <stddef.h>

#include "include/ht.h"

typedef struct entry_s {
	int key;
	size_t count;
	struct entry_t *next;
} entry_t;

struct ht {
	struct entry_t **buckets;
	size_t size;
};
