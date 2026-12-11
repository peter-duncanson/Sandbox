#include "cstring.h"

// constructor
struct string *string_new(const char *s)
{
    struct string *new = malloc(sizeof(*new));

    if (new == NULL) {
        perror("constructor string_new failed to allocate new instance");
        return NULL;
    }

    new->length = strlen(s);
    new->alloc = new->length * 2;
    new->data = calloc(sizeof(char), new->alloc);

    if (new->data == NULL) {
        perror("constructor string_new failed to allocate data");
        return NULL;
    }

    new->data = memcpy(new->data, s, new->length);
    return new;
}

// destructor
void string_del(const struct string *self)
{
    free((void *)self->data);
    free((void *)self);
}

void string_dump(const struct string *self)
{
    printf("len = %zu\nalloc = %zu\ndata = %s\n",
            self->length, self->alloc, self->data);
}

size_t string_len(const struct string *self)
{
    return self->length;
}

// 
char *string_str(const struct string *self)
{
    return self->data;
}

// void string_append(struct string *self, char c)
// {
//     if (self->alloc == self->length - 1) {
//         self.data 
//     }
// }
