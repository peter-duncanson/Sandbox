#ifndef _CSTRING_H
#define _CSTRING_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct string {
    size_t length;
    size_t alloc;
    char *data;
};

struct string *string_new(const char *s);
// destructor
void string_del(const struct string *self);
void string_dump(const struct string *self);

//methods
size_t string_len(const struct string *self);
char *string_str(const struct string *self);

void string_append(struct string *self, char c);
void string_concat(struct string *self, char *s);


#endif
