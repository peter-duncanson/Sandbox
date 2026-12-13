#include "clist.h"


int main(void)
{
    list *l = list_new();

    append(l, "hello");
    append(l, "world");

    list_print(l);

    return EXIT_SUCCESS;
}
