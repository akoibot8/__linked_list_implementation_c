#include <string.h>
#include <stdio.h>
#include <stdlib.h>

#include "parse_expression.h"
#include "linked_list.h"
#include "linked_list_array.h"

/* DONE
 * TODO: Handle the parenthasis case where parenthasis are present within the passed expression
 *	^^ as of right now we just do not allow the handler to pass through an expression containing parenthasis and having to handle the 
 *	case right this instant would result in bad implementation!
 *			Though note the scaffolding for the implemtation is well under way
 *				* Check "parse_expression.h"
 * */

int is_operator(int character)
{
    if (character == '\0')
    {
        return 0;
    }

    return strchr("*-^+/", character) != NULL;
    //return (char[]){'*', '-', '+', '/'}[character]? 1 : 0;
}


char* is_parenthasis(char character)
{
	if (character == 0)
	{
		printf("You must explicitly pass through a valid character, you passed -> %c\n", character);
		return "__test_invalid__";
	}


    printf("character -> %c\n", character);
	switch (character)
	{
		case '(': return "opening";
		case ')': return "closing";
		default: return "__test_invalid__";
	}
	return 0;
}


int get_operator_weight(char op)
{ 
    switch (op) {
        case '^':
            return 3;
        case '/':
        case '*': 
            return 2;
        case '-':
        case '+': 
            return 1;
        default: return 0; 
    }
}

int is_of_higher_precedence(char char_1, char char_2, int allow_equal_precedence)
{
    if (char_1 == '^' && char_2 == '^') {
        allow_equal_precedence = !allow_equal_precedence;
    }
    int char1_weight = get_operator_weight(char_1);
    int char2_weight = get_operator_weight(char_2);

    return (char1_weight > char2_weight) || (allow_equal_precedence && char1_weight == char2_weight);
}

char* parse_expression(char *expr,int expr_len, char *parse_operation_type)
{
    if (expr == NULL)
    {
        printf("%s\n", "you cannot parse an expression that's null...");
        return 0;
    }
    if (!strcmp(parse_operation_type, "postfix") && !strcmp(parse_operation_type, "prefix"))
    {
        printf("%s\n", "You passed an invalid parse_operation_type!");
    }
   

    linked_list_array* my_array = allocate_linked_list_array();
    char* parsed_expression = malloc(expr_len + 1);
    if (parsed_expression == NULL) return NULL;
    parsed_expression[0] = '\0'; // Initialize as empty string so strcat works safely
    /*
       we are to now scan the expression from L -> R if we want 
       infix notation, else R -> L.
    */ 

    //printf("expression: %s %c\n", expr, expr[8]);
    printf("%s %d\n", "string length -> ", expr_len);
    if (!strcmp(parse_operation_type, "postfix"))
    {
        for (int i = 0; i < expr_len;i++)
        {
            if (is_operator(expr[i]))
            {
                // Here we're going to check if the operators a parenthasis before we parse it.
                // we do this here because parenthasis (if closing) must then remove all prior parenthasis from the array before they can move on

                /*printf("ip->%s",
                    ""

                    is_parenthasis_and_type
                ) */
                while (!is_empty(my_array) && is_of_higher_precedence(my_array->top->value, expr[i], 1))
                {
                    node_t popped = pop(my_array);

                    char __t_pop[] = {popped->value, '\0'};
                    strcat(parsed_expression, __t_pop);

                    printf("new string after append %s -> ", parsed_expression);
                    free(popped);
                }

                push(my_array, expr[i]);
            } 
            else if(strcmp(is_parenthasis(expr[i]), "__test_invalid__") != 0) // its opening or close
            {

                // parenthasis check
                char* is_parenthasis_and_type = is_parenthasis(expr[i]);

                if ( is_parenthasis_and_type != NULL && strcmp(is_parenthasis_and_type,"__test_invalid__") !=0)
                {
                    printf("%s\n",is_parenthasis_and_type);
                    if (strcmp(is_parenthasis_and_type,"opening") == 0)
                    {
                        printf("pushing opening\n");
                        push(my_array,'('); // if its an opening parenthasis then push it
        
                        __print(&my_array->top, 0, 1, 1, "Hello world!");
                    } 
                    else
                    { // Its most proberbly the closing bracket since its not the closing bracket
                        
                        printf("pushing closing\n");

                        while (!is_empty(my_array) && // array must not be empty, the character must be a closing bracket, and it must
                               strcmp(is_parenthasis(my_array->top->value), "opening") != 0)
                        {
                            /* 
                             * What we're going to now do is walk the array untill the next found __closing__ character 
                             * If we then find that said closing character we must stop walking the array and make sure to pop it.
                             * */
                            
                                node_t popped = pop(my_array);
                                __print(&my_array->top, 0, 1, 1, "Hello world 2!");

                                //  TODO: Actuall parsing.
                                char __t_pop[] = {popped->value, '\0'};
                                strcat(parsed_expression, __t_pop);
                                free(popped);
                        }

                        // node_t __opening_popped__ = pop(my_array); // __opening__ bracket // BUG: we never actually pushed the opening bracket onto the stack
                        // free(__opening_popped__);
                        node_t __closing_popped__ = pop(my_array); // __closing__ bracket
                        free(__closing_popped__);

                        printf("Should have popped finale parenthasis\n");
                        __print(&my_array->top, 0, 1, 1, "Hello world 3!");
                    }
                } else 
                {
                    printf("not a parenthasis skipping -> %c %s\n",expr[i],is_parenthasis_and_type);
                }
            }
            else // not an opperator
            {
                char __t_expr[] = {expr[i], '\0'};
                strcat(parsed_expression, __t_expr);
            }
        }

            
        while (!is_empty(my_array))
        {
            node_t popped = pop(my_array);

            char __t_pop[] = {popped->value, '\0'};
            strcat(parsed_expression, __t_pop);
            free(popped);
        }
    
        //__print(&my_array->top, 0, 1, 1, "test to make sure empty");

        return parsed_expression;
    } else if (!strcmp(parse_operation_type, "prefix"))
    {
        for (int i=expr_len-1; i>=0; i--)
        {
                
            printf("i = %d, expr[i] = %c\n", i,expr[i]);

            if (is_operator(expr[i])) 
            {
                while (!is_empty(my_array) && is_of_higher_precedence(my_array->top->value, expr[i], 0))
                {
                    node_t popped = pop(my_array);

                    char __t_pop[] = {popped->value, '\0'};
                    strcat(parsed_expression, __t_pop);

                    printf("new string after append %s -> ", parsed_expression);
                    free(popped);
                }

                push(my_array, expr[i]);
                
                
            } else if(strcmp(is_parenthasis(expr[i]), "__test_invalid__") != 0) // its opening or close
            {
                char* parenthasis_type = is_parenthasis(expr[i]);

                if (strcmp(parenthasis_type,"closing") == 0)
                {
                    printf("pushing %c", expr[i]);
                    push(my_array, expr[i]);
                } else  // it must be opening
                {
                    while (!is_empty(my_array) && // array must not be empty, the character must be a closing bracket, and it must
                           strcmp(is_parenthasis(my_array->top->value), "closing") != 0)
                    {
                        /* 
                         * What we're going to now do is walk the array untill the next found __closing__ character 
                         * If we then find that said closing character we must stop walking the array and make sure to pop it.
                         * */
                            __print(&my_array->top, 0, 1, 1, "Hello world 2!");
                            node_t popped = pop(my_array);

                            //  TODO: Actuall parsing.
                            char __t_pop[] = {popped->value, '\0'};
                            printf("t poped -> %s\n", __t_pop);
                            strcat(parsed_expression, __t_pop);
                            free(popped);
                    }

                    // node_t __opening_popped__ = pop(my_array); // __opening__ bracket // BUG: we never actually pushed the opening bracket onto the stack
                    // free(__opening_popped__);
                    node_t __closing_popped__ = pop(my_array); // __closing__ bracket
                    free(__closing_popped__);

                    printf("Should have popped finale parenthasis\n");
                    __print(&my_array->top, 0, 1, 1, "Hello world 3!");

                }
            } else {
                char __t_expr[] = {expr[i], '\0'};
                strcat(parsed_expression, __t_expr);
            }
        
            //char* combined = strcat(operator_string, parsed_expression);

        }
    

        while (!is_empty(my_array) && my_array->top != NULL)
        {   
            node_t popped = pop(my_array);
            ///__print(&my_array->top, 0, 1, 1, "Hello world 2!");
            //  TODO: Actuall parsing.
            char __t_pop[] = {popped->value, '\0'};
            strcat(parsed_expression, __t_pop);
            free(popped);
        }

        // alright so post fix 
        /*
            the gist is as the following:  you are given for example this string "(2+2)*3/2"
            /*+2232


            /*+2232
        */      

    
        //strcat(parsed_expression,operator_string);
        return reverse_string_via_linked_list(parsed_expression);
    }
}
