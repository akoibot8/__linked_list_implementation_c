// #include <string.h>
#include "linked_list.h"
#include "linked_list_array.h"
#include <stdlib.h>
#include <string.h>


node_t string_to_linked_list(char* str, int _rev)
{
    if (str == NULL)
    {
        return 0;
    }
    
    int length = strlen(str);
    
    node_t __list_head = allocate_node();

    for (int i = 0; i < length; i++)
    {
        _rev? insert_to_back(&__list_head, str[i]) 
            : insert_to_front(&__list_head, str[i]);
    }
    
    //printf("%d\n", HEAD->value); 
    return __list_head;
}


char* reverse_string_via_linked_list(char* str)
{
    if (str == NULL)
    {
        return 0;
    }
    
    int length = strlen(str);
    linked_list_array* __list_head = allocate_linked_list_array();

    for (int i =0; i < length; i++)
    {
        push(__list_head, str[i]);
    }
    push(__list_head, '\0'); // this must always be last because of LIFO
    //hello\0 -> \0olleh -> this is if we had just pushed it according to the for loop
    //hello\0 -> olleh\0 -> this is if we push it after

    //__print(&__list_head->top,1, 1,1, "TEST SHIT");
    
    char* string = (char*)malloc(length + 1);
    string[0] = '\0';

    while (__list_head->top != NULL)
    {
        node_t popped = pop(__list_head);
        char temp_string[] = {popped->value,'\0'};
        
        strcat(string, temp_string);
        free(popped);
    }
    // node_t popped = pop(__list_head);
    // char temp_string[] = {popped->value,'\0'};
    // 
    // strcat(string, temp_string);
    // free(popped);

    //printf("%d\n", HEAD->value); 
    return string;
}

// int main()
// {
//     char our_string[] = "hello";
//
//     char* reversed_string = reverse_string_via_linked_list(our_string);
//     
//     printf("%s\n", reversed_string);
//
//     return 0;
// }
