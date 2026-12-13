#include "cstring.h"



int main(void)
{
    string *s = string_new();
    string_append(s, 'a');
    string_dump(s);

    string_appends(s, "Hello, world!");
    string_dump(s);
    printf("test: %s\n", string_str(s));
    
    char *p = s->data;
    free(p);



    string_free(s);
    return EXIT_SUCCESS;
}
