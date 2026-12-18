#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define NUM_BUCKET 8

typedef struct hash_map_entry {
    char *key;
    ssize_t value;
    struct hash_map_entry *__prev;
    struct hash_map_entry *__next;
} HashMapEntry;

typedef struct hash_map {
    ssize_t __buckets;
    ssize_t __count;
    struct hash_map_entry *__heads[NUM_BUCKET];
    struct hash_map_entry *__tails[NUM_BUCKET];

    bool (*get)(struct hash_map *self, char *key, ssize_t *retr_val);
    void (*add)(struct hash_map *self, char *key, ssize_t value);
    void (*print)(struct hash_map *self);
} HashMap;

static ssize_t get_bucket(char *str, ssize_t buckets)
{
    size_t hash = 123456;
    // printf("\nHashing %s\n", str);

    if (str == NULL) {
        return 0;
    }

    for ( ; *str; str++) {
        hash = (hash << 3) ^ *str;
        // printf("%c 0x%08lx %zu\n", *str, hash, hash % buckets);
    }

    return hash % buckets;
}

// Searches the Hash Map for a value based on a key. 
static struct hash_map_entry *__hash_map_find(struct hash_map *self, char *key, ssize_t bucket)
{
    if (self == NULL || key == NULL) {
        return NULL;
    }

    struct hash_map_entry *curr;
    for (curr = self->__heads[bucket]; curr != NULL; curr = curr->__next) {
        if (strcmp(key, curr->key) == 0) {
            return curr;
        }
    }
    return NULL;
}

// static ssize_t __hash_map_get(struct hash_map *self, char *key, ssize_t def)
// {
//     ssize_t bucket = get_bucket(key, self->__buckets);
//     struct hash_map_entry *retr = __hash_map_find(self, key, bucket);
//     if (retr == NULL) {
//         return def;
//     }
//     return retr->value;
// }

static bool __hash_map_get(struct hash_map *self, char *key, ssize_t *retr_val)
{
    ssize_t bucket = get_bucket(key, self->__buckets);
    struct hash_map_entry *retr = __hash_map_find(self, key, bucket);
    if (retr == NULL) {
        return false;
    }
    *retr_val = retr->value;
    return true;
}

static void __hash_map_put(struct hash_map *self, char *key, ssize_t value)
{
    ssize_t bucket;
    struct hash_map_entry *old;
    struct hash_map_entry *new;
    char *new_key;
    char *new_value;

    bucket = get_bucket(key, self->__buckets);
    old = __hash_map_find(self, key, bucket);
    if (old != NULL) {
        old->value = value;
        return;
    }
    // not found, time to insert
    new = malloc(sizeof(*new));
    if (new == NULL) {
        perror("Failed to allocate memory in __hash_map_put");
        return;
    }
    new->__next = NULL;

    if (self->__heads[bucket] == NULL) {
        self->__heads[bucket] = new;
    }
    if (self->__tails[bucket] != NULL) {
        self->__tails[bucket]->__next = new;
    }
    new->__prev = self->__tails[bucket];
    self->__tails[bucket] = new;

    new->key = key;
    new->value = value;
    
    self->__count += 1;
}

static void __hash_map_print(struct hash_map *self)
{
    struct hash_map_entry *curr;

    printf("Object HashMap @ %p count = %ld buckets = %ld\n",
            self, self->__count, self->__buckets);
    for (ssize_t i = 0; i < self->__buckets; i++) {
        for (curr = self->__heads[i]; curr != NULL; curr = curr->__next) {
            printf(" %s=%ld [%ld]\n", curr->key, curr->value, i);
        }
    }
}

struct hash_map *hash_map_new(void)
{
    struct hash_map *p = malloc(sizeof(*p));
    if (p == NULL) {
        perror("Failed to create new hash map.");
        return NULL;
    }

    p->__buckets = NUM_BUCKET;
    for (ssize_t i = 0; i < p->__buckets; i++) {
        p->__heads[i] = NULL;
        p->__tails[i] = NULL;
    }

    p->__count = 0;

    p->get = __hash_map_get;
    p->add = __hash_map_put;
    p->print = __hash_map_print;
    
    return p;
}



int main(void)
{
    HashMap *h = hash_map_new();

    h->add(h, "A", 1);
    h->print(h);
    h->add(h, "A", 2);
    h->print(h);

    ssize_t x = h->get(h, "A", &x);
    // ssize_t x = h->get(h, "A", -1);
    // ssize_t k = h->get(h, "B", -1);
    
    printf("%ld\n%ld\n", x, x);

    return EXIT_SUCCESS;
}
