#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

typedef struct {
    char *data;
    size_t alloc;
    size_t len;
} String;

// typedef struct {
//     String *
// } StringSlice;

String *string_new(char *s)
{
    String *new = malloc(sizeof(*new));
    if (new == NULL) {
        perror("Failed to create new string.");
        return NULL;
    }
    new->len = strlen(s);
    new->alloc = strlen(s);     // change later prob
    new->data = malloc(new->len);
    memcpy(new->data, s, strlen(s));
    return new;
}

/*
Searches `String` pointed to by `s` for `token`. Returns `true` if the token
is found, otherwise `false`.
*/
static inline bool string_contains(String *s, const char *token)
{
    bool found = false;
    size_t tok_search = 1;
    for (size_t i = 0; i < s->len; i++) {
        if (s->data[i] == token[0]) {
            printf("Found match: %c\n", s->data[i]);
            tok_search = 1;
            found = true;
            for (size_t j = i + 1; j < s->len; j++) {
                if (tok_search == strlen(token) && found) {
                    return true;
                }
                if (s->data[j] != token[tok_search]) {
                    printf("NOT match: %c %c\n", s->data[j], token[tok_search]);
                    found = false;
                    break;
                } else {
                    tok_search++;
                    continue;
                }
            }
        }         
    }
    return false;
}

bool string_eq(String *a, String *b)
{
    if (a->len != b->len) {
        return false;
    }
    for (size_t i = 0; i < a->len; i++) {
        if (a->data[i] != b->data[i]) {
            return false;
        }
    }
    return true;
}
//
// bool string_prefix(String *s, )
//
// static void string_free(String *s)
// {
//     free(s->data);
//     free(s);
// }
//




int main(void)
{
    String *p = string_new("This is not a string");
    //
    if (string_contains(p, "is")) {
        printf("IT WAS FOUND!\n");
    }
    printf("%s\n", p->data);
    // printf("%zu\n", sizeof(String *));

    // printf("%zu\n", sizeof(s));
    // printf("%s\n", s);

    return EXIT_SUCCESS;
}
