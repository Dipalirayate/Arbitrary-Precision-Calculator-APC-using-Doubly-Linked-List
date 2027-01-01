#include <stdio.h>
#include <stdlib.h>
#include "div.h"
#include "common.h"
#include "sub.h"

static void free_div_list(Dlist **head, Dlist **tail)
{
    Dlist *temp;

    while(*head != NULL)
    {
        temp = *head;
        *head = (*head)->next;
        free(temp);
    }
    *tail = NULL;
}

static void remove_leading_zeros(Dlist **head, Dlist **tail)
{
    Dlist *temp;
    while(*head != NULL && (*head)->data==0 && (*head)->next != NULL)
    {
        temp = *head;

        *head = (*head)->next;
        (*head)->prev = NULL;
        free(temp);
    }
    if(*head == NULL)
    *tail = NULL;
}
 int is_zero(Dlist *head)
{
    while(head != NULL)
    {
        if(head->data != 0)
        return 0;

        head = head->next;
    }
    return 1;
}

int division(Dlist *head1, Dlist *tail1,
             Dlist *head2, Dlist *tail2,
             Dlist **head_res, Dlist **tail_res)

             
{
    Dlist *r_head = NULL;            // Head of the temporary remainder list

    Dlist *r_tail = NULL;            // Tail of the temporary remainder list

    Dlist *temp = head1;             // Pointer to traverse dividend from left to right

    Dlist *new_head = NULL;          // Head of the new remainder after subtraction

    Dlist *new_tail = NULL;          // Tail of the new remainder after subtraction

    int count;                       // Stores how many times divisor is subtracted

    int sign;                        // Stores the sign returned by subtraction

    int cmp;                         // Stores comparison result


    /* Initialize quotient list */
    *head_res = NULL;                // Initially quotient head is NULL

    *tail_res = NULL;                // Initially quotient tail is NULL

    if(head1 == NULL)
    return FAILURE;

    if (is_zero(head2))              // Check whether divisor contains only zeros
        return FAILURE;              // Division by zero is not allowed


     while (temp != NULL)             // Continue until all dividend digits are processed
    {
        /* Bring down the next dividend digit */
        if (insert_last(&r_head, &r_tail, temp->data) == FAILURE)
        {
            free_div_list(&r_head, &r_tail);       // Free temporary remainder list

            free_div_list(head_res, tail_res);     // Free quotient list

            return FAILURE;                        // Stop if insertion fails
        }

        remove_leading_zeros(&r_head, &r_tail);

        count=0;

        cmp=compare_lists(r_head, head2);

        while(cmp >= 0)
        {
            new_head = NULL;
            new_tail = NULL;

            if(subtraction(r_head, r_tail, head2, tail2, &new_head, &new_tail, &sign)==FAILURE)
            {
               free_div_list(&r_head, &r_tail);       // Free old remainder list

                free_div_list(&new_head, &new_tail);   // Free new remainder list

                free_div_list(head_res, tail_res);     // Free quotient list

                return FAILURE;  
            }

             free_div_list(&r_head, &r_tail);

             r_head = new_head;             // Make new remainder head the current head

            r_tail = new_tail;

            new_head = NULL;
            new_tail = NULL;
             count++;

              remove_leading_zeros(&r_head, &r_tail);

              cmp = compare_lists(r_head, head2);
        }

        if (insert_last(head_res, tail_res, count) == FAILURE)
        {
            free_div_list(&r_head, &r_tail);       // Free temporary remainder list

            free_div_list(head_res, tail_res);    // Free quotient list

            return FAILURE;                       // Stop if insertion fails
        }

        temp = temp->next;
    }

    remove_leading_zeros(head_res, tail_res);

    free_div_list(&r_head, &r_tail);

    return SUCCESS;
}   