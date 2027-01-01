#include "stack.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

stack_t* allocate_stack(int stack_size, const size_t element_size_t, const int never_increase_stack_size_when_full, const int _max_allowed_stack_size)
{
    if (stack_size <= 0 || element_size_t == 0) return NULL;
    stack_t* stack = malloc(sizeof(stack_t));
    if (!stack) return NULL;
    void* data_block = malloc(element_size_t * stack_size);
    if (!data_block) {free(stack); return NULL;}
    if (stack_size > _max_allowed_stack_size) {
        printf("stack_size may not exceed _max_allowed_stack_size(%d)", _max_allowed_stack_size);
        free(stack);
        free(data_block);
        return NULL;
    }

    stack->stack_size = stack_size;
    stack->data_block = data_block;
    stack->_size_of_elements = element_size_t;
    stack->_never_increase_size = never_increase_stack_size_when_full;
    stack->_max_allowed_size = _max_allowed_stack_size;
    stack->top = -1;

    return stack;
}


int push(stack_t* stack, const void* element)
{
    if (sizeof(size_t) != sizeof(stack->_size_of_elements)) return 1;
    
    if (is_full(stack))
    {
        if (stack->_never_increase_size == 1) return 1;
        if (stack->stack_size >= stack->_max_allowed_size) return 1;
        /* 
           if it's going to exceed the max allowed stack size / 2 at its current
           size, then it will when its multiplied by 2, so may as well clamp it.
        */
        int new_max_size = stack->stack_size > stack->_max_allowed_size / 2
            ? stack->_max_allowed_size : stack->stack_size * 2;

        void* new_mem =  realloc(stack->data_block, new_max_size * stack->_size_of_elements);
        if (!new_mem) return 1;
        stack->data_block = new_mem;
        stack->stack_size = new_max_size;
    }


    stack->top ++;
    char* offset = (char*)stack->data_block + (stack->top * stack->_size_of_elements);
    memcpy(offset, element, stack->_size_of_elements);
    //printf("offset: %p, starting_offset: %p\n", offset, stack->data_block);
    return 0;
}


int pop(stack_t* stack, void *out_dest)
{
    if (is_empty(stack) || !out_dest) return 1;  
    char* offset = (char*)stack->data_block + (stack->top * stack->_size_of_elements);
    memcpy(out_dest, offset, stack->_size_of_elements);
    //printf("offset_2: %p, starting_offset_2: %p\n", offset, stack->data_block);
    stack->top --;
    return 0;
}

int is_empty(stack_t *stack)
{
    return (stack->top == -1)? 1: 0;
}


int is_full(stack_t *stack)
{
    return (stack->top == stack->stack_size - 1)? 1: 0;
}


void destroy_stack(stack_t *stack)
{
    free(stack->data_block);
    free(stack);
}
