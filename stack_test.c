#include "stack.h"

int main()
{
    stack_t* my_int_stack = allocate_stack(2, 4);
    
    int x = 2;
    int y = 4;
    push(my_int_stack, &x);
    push(my_int_stack, &y);

    int my_popped_value;
    int my_popped_second_value;
    int success;
    success =(int)pop(my_int_stack, &my_popped_value);
    printf("val:: %d\n",my_popped_value);
    success =(int)pop(my_int_stack, &my_popped_value);
    printf("val:: %d\n",my_popped_value);

    destroy_stack(my_int_stack);

    return 0;
}
