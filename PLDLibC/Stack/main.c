#include "stack.h"

int main(void)
{
    Stack *s = stack_new(10);

    push(s, 1);
    push(s, 2);
    push(s, 3);
    push(s, 4);
    push(s, 5);
    
    print_stack(s);


    return 0;
}
