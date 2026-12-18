#ifndef __MAP_H
#define __MAP_H

#include <stdio.h>
#include <stdlib.h>

struct map_entry {
    char *key;
    ssize_t value;
    struct map_entry *__prev;
    struct map_entry *__next;
};

typedef struct map {
    struct map_entry *__head;
    struct map_entry *__tail;
    size_t __count;

    void (*add)(struct map *self, char *key, ssize_t value);
    ssize_t (*get)(struct map *self, char *key, ssize_t def);
    size_t (*size)(struct map *self);
    void (*print)(struct map *self);
    void (*free)(struct map *self);
} Map;

static size_t __map_size(struct map *self)
{
    return self->__count;
}

/*
Print the contents of `self`, an instance of `Map` to `stdout`.
*/
static void __map_print(struct map *self)
{
    if (self == NULL) {
        return;
    }
    struct map_entry *curr;
    printf("Map count = %ld\n", self->__count);
    for (curr = self->__head; curr != NULL; curr = curr->__next) {
        printf("  %s=%ld\n", curr->key, curr->value);
    }
}

/*
Add or update an entry to the `Map`.
*/
static void __map_put(struct map *self, char *key, ssize_t value)
{
    // TODO
}

/*
Locate and return the value for the corresponding key or a default value.
*/
static ssize_t __map_get(struct map *self, char *key, ssize_t def)
{
    struct map_entry *found = __map_find(self, key);
    if (found == NULL) {
        return def;
    }
    return found->value;
}

/*
Destructor for a `Map` object.
*/
static void __map_free(struct map *self)
{
    if (self == NULL) {
        return;
    }
    struct map_entry *curr;
    struct map_entry *next;
    curr = self->__head;
    while (curr != NULL) {
        free(curr->key);
        next = curr->__next;
        free(curr);
        curr = next;
    }
    free((void *)self);
}

/*
Constructor
*/
static Map *map_new(void)
{
    struct map *p = malloc(sizeof(*p));
    if (p == NULL) {
        perror("Failed to create a new map.");
        return NULL;
    }

    p->__head = NULL;
    p->__tail = NULL;
    p->__count = 0;

    p->put = &__map_put;
    p->get = &__map_get;
    p->size = &__map_size;
    p->print = &__map_print;
    p->free = &__map_free;

    return p;
}
#endif /* __MAP_H */
