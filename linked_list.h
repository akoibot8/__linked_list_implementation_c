#pragma once
#include <stdio.h>
#include <stdlib.h>

// Unlike cpp everthings essentially just public

/*  __mem__layout
    in our case a node is comprised of 22 bytes,
    In C, a pointer is always 8 bytes that is when refering to modern 64 bit architecture,
    we have, 2 of these pointers (one for traversing backwards and the other for going foward).
    An interger value is always stored as 4 bytes (32 bits)

    8 
    --- +
    8
    --- +
    4
    --- 
     == 22
    
     NOTE: the compiler might also buffer as for reason's it only knows 
           so in reality we might actually end up takng 

           24 bits ^^^.
*/
typedef struct node
{
    struct node* next; 
    struct node* previous;

    int value;

} node;

typedef node* node_t;


/**
    Allocates memory for a node.
    :WARN: A node takes up around 24 bits
**/
node_t allocate_node();

/*
   int, according to this function is a testament to whether or not
   we failed to insert. (0 == success, -1 == failure)

   the NODE_HEAD must be passed via reference &
   @param NODE_HEAD node_t* 

*/
int insert_to_front(node_t* NODE_HEAD, int value);

/*
   litterally just puts the characters of the given string into a
   linked list.

   NOTE:  this allocates a linked list / memory

   @param string char* -> the string you wish to convert to linked list
   @param int rev -> whether or not to return the linked list with the tail as head
   @return node_t
*/
node_t string_to_linked_list(char* string, int rev);

/*
    A fucking horror but it does exactly as it says it does.
    if you don't want the string reversed but you wanna make it a linked list
    for whatever reason use @string_to_linked_list

   @param string char* -> the string you wish to convert to linked list
   @return char* -> the string but reversed
*/
char* reverse_string_via_linked_list(char* string);
/*
   does exactly as it says and inserts a node to the tail of the linked list

   @param NODE_HEAD node_t* -> the HEAD of the linked list you wish to insert the given value to the back of
   @param int value -> the value you wish to insert to the tail
*/
int insert_to_back(node_t* NODE_HEAD, int value);

/*
   prints what ever is inside the given linked list
   NOTE: that head must be passed via reference.
   
   you may also chooose how the list will be dispayed through the inverse booolean

   @param NODE_HEAD node_t* -> The head of the linked list you wish to print the contents of 
   @param int inverse -> whether or not to print from tail to head (usually from head to tail)
   @param int __print_a_characters -> whether or not to print the contents as characters (if they are valid ascii)
   @param int include_print_headers -> whether or not to include string headers ( for debuging)
   @param char* optional_header_string -> The text within the print headers (only if include_print_headers is true)
*/
void  __print(node_t* HEAD,int inverse, int __print_as_characters, int include_print_headers, char* optional_header_string);


