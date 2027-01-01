#include <stdio.h>
/*
   @Akoi Deng 2026 
    proper stack implementation that isnt dynamic like that of the linked list implementation of a stack
    a stack may only hold a number of elements of the same
    data type.
    
    this stops memory management from getting complicated because
    if we were to hold 
    
    so first, what we will do is we will ask the caller the following questions
    first quesstion is how many elements do they plan on initially storing in this stack
    and second what is the size of each of those elements.
    
    once we have those two critical peices of information we will then allocate enough dynamic memory for the members of the stack 
    and we also allocate some more dynamic memory for where the data that the stack host's will live. at first we will only allocate enough memory for
    how many elements the user tells us the stack will host (element_size_t * stack_size), this can change though unless _never_increase_size flagg is set. in the case where the flag is set
    we will never try to grow the memory block allocated for the elements, though if its not set we will grow the memory block allocated for the elements by doubling it when we run out of space.


    stack_t stack = allocate_stack()
    
    stack->pop() --> returns whatever the element that was top of stack was.
        

    stack->push(data) --> push an element onto the stack, must be of the same _t as the stack.
    If it cannot be of the same _t then atleast make sure its the same amount of bytes as the elements in the stack so 
    when were prowling through mememory we are still able to find it without weird fuckin offsets and shit

*/


typedef struct stack
{
    int stack_size;
    void* data_block;

    size_t _size_of_elements;
    int _never_increase_size; // for if you wanna have a set amount of elements within the stack
    int _max_allowed_size;

    int top;
} stack_t;


/*
    simply creates enough space for a stack and returns
    that handle to that stretch of memory to you.

    @param size -> the initial size of the stack 
    @param size_t element_size_t -> the size of each element in the stack
    @param const int _never_increase_stack_size_when_full -> whether or not the size of this
        stack stays constant forever. you may not change this after setting it once. and if set we automatically increase the stack size untill
        we reach the _max_allowed_stack_size
    @param const int _max_allowed_stack_size -> the maximum allowed size the table is allowed to grow to. defaults to 50.
    @return stack_t
*/
stack_t* allocate_stack(int size, const size_t element_size_t, const int never_increase_stack_size_when_full, const int _max_allowed_stack_size);

/*
    pushe's an element onto the stack
    the element must have the same amount of bytes as the _size_of_elements of the stack.
    
    @param stack_t* stack -> a pointer to the memory acting as stack
    @param const void* element -> a blind pointer to an element of any type / size
    return -> 1 if failure occures else 0;
*/
int push(stack_t* stack, const void* element);

/*
    returns true if the given stack is empty else false

    @param stack_t* stack -> a pointer to the memory acting as stack
    @return int -> 0 || 1 depending on whether or not the stack is empty
*/
int is_empty(stack_t* stack);


/*
    returns true if the given stack is full else false

    @param stack_t* stack -> a pointer to the memory acting as stack
    @return int -> 0 || 1 depending on whether or not the stack is full
*/
int is_full(stack_t* stack);



int __print(stack_t* stack);


/*
    pops the element at the top of the stack.

    NOTE:
    because element's may be of any type (they are pointed to be a void pointer)
    we cannot easily return them as the return value of this function because
    we would run into a few troubling scanarios. One is that we would really only have one data type to return 
    a popped value as which is void*, this is the root of our problem because the void pointer may be pointing at something
    that isn't exactly convinient for us or the caller, the void pointer would mean that the memory adress of the value is to be returned, but what if that memory
    adress is written over by something that we push later on? we can't really solve that issue cleanly, say we were to allocate some memory on our current stack frame inside pop()
    that would't really work because the stack frame is abolished once the function is done executing and just like that our pointer is now pointing at garbage. the only way to really solve this is if we were to allocate 
    heap memory and set the data of that memory to be the value then return that handle to the caller, but that's insanly inefficient as we are then allocating heap memory for everythign we pop from the stack and the caller can get
    overwhelmed by having to remeber to free all that memory. That's why I belive the best way to go about this is to have the caller give us a void* to memory that they decided to make themselves, that may be memory on their stack frame
    or memory they decided to make on their own accord on the heap. whatever it is its no longer our problem as we can just write the popped value over there and forget about it.

    
    @param stack_t* stack -> a pointer to the memory acting as stack
    @param void* out_dest -> a pointer to the callers given storage block to store the popped value
    @return -> 1 if failure occures else 0;
*/
int pop(stack_t* stack, void* out_dest);


/*
    destroys the given stack, cleaning up its heap allocated memory
    @param stack_t* stack -> the given stack
*/
void destroy_stack(stack_t* stack);

