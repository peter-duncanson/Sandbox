#ifndef C_LIST_H
#define C_LIST_H
#include <stdio.h>
#include <stdlib.h>

struct lnode {
    char *data;
    struct lnode *next;
};

typedef struct clist {
    struct lnode *head;
    struct lnode *tail;
    size_t count;
} List;

// Creates a new `List` and returns a `List *` to the new List.
static struct clist *list_new(void)
{
    struct clist *p = (struct clist *)malloc(sizeof(*p));
    p->head = NULL;
    p->tail = NULL;
    p->count = 0;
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
    // TODO
}

static size_t list_len(const struct clist *self)
{
    // TODO
}

static void append(struct clist *self, char *str)
{
    // TODO
}

static size_t index(struct clist *self, char *str)
{
    // TODO
}


#endif // C_LIST_H
