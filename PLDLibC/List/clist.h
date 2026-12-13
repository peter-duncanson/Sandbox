#ifndef C_LIST_H
#define C_LIST_H
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct lnode {
    char *data;
    struct lnode *next;
};

typedef struct clist {
    struct lnode *head;
    struct lnode *tail;
    size_t length;
} list;

// Creates a new `List` and returns a `List *` to the new List.
static struct clist *list_new(void)
{
    struct clist *p = malloc(sizeof(*p));
    if (p == NULL) {
        perror("Failed to create new list object.");
        return NULL;
    }

    p->head = NULL;
    p->tail = NULL;
    p->length = 0;
    return p;
}

// Free a `List`
static void list_free(struct clist *self)
{
    if (self == NULL) {
        return;
    }

    struct lnode *current;
    struct lnode *next;

    current = self->head;

    while (current != NULL) {
        free(current->data);
        next = current->next;
        free(current);
        current = next;
    }
    free((void *)self);
}

static void list_print(struct clist *self)
{
    // struct clist *p = self;
    printf("[ ");
    for (struct lnode *p = self->head; p != NULL; p = p->next) {
        printf("%s ", p->data);
    }
    printf("]\n");
}

static size_t list_len(const struct clist *self)
{
    return self->length;
}

static void append(struct clist *self, char *str)
{
    struct lnode *new = malloc(sizeof(*new));
    if (new == NULL) {
        perror("Failed to allocate memeory to append to list.");
        return;
    }
    
    if (self->length == 0) {
        self->head = new;
        self->tail = new;
    } else {
        self->tail->next = new;
    }

    new->next = NULL;
    new->data = malloc(strlen(str) + 1);
    self->tail = new;
    self->length += 1;
    memcpy(new->data, str, strlen(str));
}

// static size_t index(struct clist *self, char *str)
// {
//     // TODO
// }


#endif // C_LIST_H
