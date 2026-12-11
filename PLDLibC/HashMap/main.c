#include <stdio.h>
#include <stdlib.h>

typedef struct map_entry {
    char *key;
    ssize_t value;
    struct map_entry *__prev;
    struct map_entry *__next;
} MapEntry;

typedef struct list_map {
    struct map_entry *__head;
    struct map_entry *__tail;
} ListMap;

typedef struct hash_map_entry {
    char *key;
    ssize_t value;
    struct hash_map_entry *__prev;
    struct hash_map_entry *__next;
} HashMapEntry;

typedef struct hash_map {
    ssize_t __buckets;
    struct hash_map_entry *__heads[8];
    struct hash_map_entry *__tails[8];
} HashMap;

ssize_t get_bucket(char *str, ssize_t buckets)
{
    size_t hash = 123456;
    printf("\nHashing %s\n", str);

    if (str == NULL) {
        return 0;
    }

    for ( ; *str; str++) {
        hash = (hash << 3) ^ *str;
        printf("%c 0x%08lx %zu\n", *str, hash, hash % buckets);
    }

    return hash % buckets;
}


int main(void)
{
    ssize_t h;
    h = get_bucket("Hi", 8);
    h = get_bucket("Hello", 8);
    h = get_bucket("World", 8);

    return EXIT_SUCCESS;
}
