#ifndef CSTRING_H
#define CSTRING_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct cstring {
    size_t length;
    size_t alloc;      // the length of the data
    char *data;
} string;

/*
Constructor - allocate memory for a `string`.
Returns a pointer to a `string` object or `NULL` if failure.
*/
static struct cstring *string_new(void)
{
    struct cstring *p = malloc(sizeof(*p));
    if (p == NULL) {
        perror("Failed to allocate memory for a new string.");
        return NULL;
    }

    p->length = 0;
    p->alloc = 10;
    p->data = malloc(10);
    p->data[0] = '\0';

    return p;
}

/*
Destructor - free a `string` object.
*/
static void string_free(const struct cstring *self)
{
    free((void *)self->data);
    free((void *)self);
}

/*
Print data and metadata for `string` object.
*/
static void string_dump(const struct cstring *self)
{
    printf("length = %zu\nalloc = %zu\ndata = %s\n",
            self->length, self->alloc, self->data);
}

static size_t string_len(const struct cstring *self)
{
    return self->length;
}

/*
Returns a pointer to the null terminated char array within `string`.
*/
static char *string_str(const struct cstring *self)
{
    return self->data;
}

/*
Appends character `c` to existing `string` object.
*/
static void string_append(struct cstring *self, char c)
{
    if (self->length >= self->alloc - 2) {
        self->alloc = self->alloc + 10;
        self->data = realloc(self->data, self->alloc);
    }
    self->data[self->length] = c;
    self->data[self->length + 1] = '\0';
    self->length += 1;
}

/*
Appends null terminated string literal or char array `s` to `string` object.
*/
static void string_appends(struct cstring *self, char *s)
{
    char *p = s;
    while (*p) {
        string_append(self, *p++);
    }
}


static void string_from(struct cstring *self, char *s)
{
    // TODO
}

#endif
