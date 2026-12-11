#ifndef DICT_H
#define DICT_H

#include <stdlib.h>
#include <stdio.h>

struct dnode {
    char *key;
    char *value;
    struct dnode *next;
};

struct dict {
    struct dnode *head;
    struct dnode *tail;
    size_t count;
};

// Constructor
static struct dict *dict_new(void)
{
    struct dict *p = (struct dict *)malloc(sizeof(*p));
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
static void dict_free(struct dict *self)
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

static size_t dict_len(const struct dict *self)
{
    return self->count;
}

static void dict_print(struct dict *self)
{
   // TODO
}

// Finds a node with a certain key and returns the node.
static struct dnode *dict_find(struct dict *self, char *key)
{
    // TODO
}

// Returns the value at a specific key. Returns `NULL` if the key is not found.
static char *dict_get(struct dict *self, char *key)
{
    struct dnode *entry = dict_find(self, key);
}




#endif // DICT_H
