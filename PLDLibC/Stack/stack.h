#ifndef __STACK_H
#define __STACK_H

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_STACK_SIZE 10000

struct stack_node {
    size_t __value;
    struct stack_node *__prev;
};

typedef struct {
    struct stack_node *__top;
    size_t __size;
} Stack;

static Stack *stack_new(size_t stack_size)
{

    Stack *s = malloc(sizeof(*s) * stack_size);
    if (s == NULL) {
        perror("allocation for new stack failed.");
        return NULL;
    }

    s->__size = 0;
    s->__top = NULL;

    return s;
}

static void push(Stack *s, ssize_t new_value)
{
    struct stack_node *new = malloc(sizeof(*new));
    if (new == NULL) {
        perror("Failed to push to stack, malloc failed");
        return;
    }
    if (s->__size == 0) {
        new->__prev = NULL;
    } else {
        new->__prev = s->__top;
    }
    s->__top = new;
    s->__size += 1;
    new->__value = new_value;

}

static ssize_t pop(Stack *s)
{
    if (s->__size == 0) {
        perror("Attempt to pop from an empty stack");
        return 0;
    }
    
    ssize_t pop_value = s->__top->__value;
    struct stack_node *old = s->__top;
    s->__top = s->__top->__prev;

    free(old);

    return pop_value;
}

static void print_stack(Stack *s)
{
    struct stack_node *p = NULL;
    puts(" --- Stack ---");
    for (p = s->__top; p != NULL; p = p->__prev) {
        printf("%zu\n", p->__value);
    }
}


#endif /* __STACK_H */
