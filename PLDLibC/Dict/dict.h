#ifndef DICT_H
#define DICT_H

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

struct dnode {
    char *key;
    char *value;
    struct dnode *next;
};

typedef struct cdict {
    struct dnode *head;
    struct dnode *tail;
    size_t count;
} dict;

// Constructor
static struct cdict *dict_new(void)
{
    struct cdict *p = malloc(sizeof(*p));
    if (p == NULL) {
        perror("malloc returned null pointer in function dict_new.");
        return NULL;
    }

    p->head = NULL;
    p->tail = NULL;
    p->count = 0;
    return p;
}

// Destructor
static void dict_free(struct cdict *self)
{
    if (self->head == NULL) {
        free((void *)self);
        return;
    }

    struct dnode *current;
    struct dnode *next;
    current = self->head;

    while (current != NULL) {
        free(current->key);
        free(current->value);
        next = current->next;
        free(current);
        current = next;
    }

    free((void *)self);
}

static size_t dict_len(const struct cdict *self)
{
    return self->count;
}

static void dict_print(struct cdict *self)
{
    for (struct dnode *p = self->head; p != NULL; p = p->next) {
        printf("%s: %s\n", p->key, p->value);
    }
}

// Finds a node with a certain key and returns the node.
static struct dnode *dict_find(struct cdict *self, char *key)
{
    for (struct dnode *p = self->head; p != NULL; p = p->next) {
        if (memcmp(p->key, key, strlen(p->key)) == 0) {
            return p;
        }
    }
    return NULL;
}

// Returns the value at a specific key. Returns `NULL` if the key is not found.
static char *dict_get(struct cdict *self, char *key)
{
    struct dnode *entry = dict_find(self, key);
    if (entry == NULL) {
        return NULL;
    }
    return entry->value;
}

static void dict_add(struct cdict *self, char *key, char *value)
{
    struct dnode *old = dict_find(self, key);

    if (old != NULL) {
        free(old->value);
        old->value = malloc(strlen(value) + 1);
        memcpy(old->value, value, strlen(value) + 1);
    } else {
        struct dnode *new = malloc(sizeof(*new));
        if (new == NULL) {
            perror("Failed to allocate memory for new dict member.");
            return;
        }
        new->next = NULL;
        if (self->count == 0) {
            self->head = new;
        } else {
            self->tail->next = new;
        }
        self->tail = new;
        self->count += 1;

        new->key = malloc(strlen(key) + 1);
        memcpy(new->key, key, strlen(key) + 1);
        new->value = malloc(strlen(value) + 1);
        memcpy(new->value, value, strlen(value) + 1);
    }
}



#endif // DICT_H
