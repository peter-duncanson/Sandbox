#include "dict.h"

int main(void)
{
    dict *d = dict_new();

    dict_add(d, "a", "12345");
    dict_add(d, "b", "2");
    dict_print(d);

    dict_add(d, "b", "3");
    dict_print(d);

    printf("%s\n", dict_get(d, "a"));

    dict_free(d);
    return EXIT_SUCCESS;
}
