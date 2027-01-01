
#include <stdio.h>       // Includes standard input/output functions
#include <stdlib.h>      // Includes malloc() and free() functions

#include "mul.h"         // Includes multiplication function declaration
#include "common.h"      // Includes common functions and DLL declarations
#include "add.h"         // Includes addition function declaration


// Function to free temporary doubly linked lists
void free_list(Dlist **head, Dlist **tail)
{
    Dlist *temp;         // Temporary pointer to store the current node

    while (*head != NULL)   // Continue until the list becomes empty
    {
        temp = *head;        // Store the current first node

        *head = (*head)->next; // Move head to the next node

        free(temp);          // Free the previous first node
    }

    *tail = NULL;            // Set tail to NULL after freeing the list
}


// Function to multiply the first number by a single digit
int multiply_digit(Dlist *tail1, int digit, int zeros,
                   Dlist **head, Dlist **tail)
{
    int res;                 // Stores multiplication result
    int carry = 0;           // Stores carry generated during multiplication

    Dlist *temp = tail1;     // Start traversing the first number from its tail

    // Check whether the current digit is zero
    if (digit == 0)
    {
        // Insert zero into the partial product list
        if (insert_first(head, tail, 0) == FAILURE)
            return FAILURE;  // Return failure if insertion fails

        return SUCCESS;      // Return success because multiplication is complete
    }

    // Traverse the first number from right to left
    while (temp != NULL)
    {
        // Multiply current digit by the given digit and add previous carry
        res = (temp->data * digit) + carry;

        // Insert the last digit of the result at the beginning
        if (insert_first(head, tail, res % 10) == FAILURE)
            return FAILURE;  // Return failure if insertion fails

        // Calculate the carry for the next multiplication
        carry = res / 10;

        // Move to the previous node of the first number
        temp = temp->prev;
    }

    // Check whether any carry remains after multiplication
    if (carry != 0)
    {
        // Insert the remaining carry at the beginning
        if (insert_first(head, tail, carry) == FAILURE)
            return FAILURE;  // Return failure if insertion fails
    }

    // Add positional zeros at the end of the partial product
    while (zeros > 0)
    {
        // Insert zero at the end of the list
        if (insert_last(head, tail, 0) == FAILURE)
            return FAILURE;  // Return failure if insertion fails

        zeros--;             // Decrease the zero counter
    }

    return SUCCESS;          // Return success after multiplication
}


// Function to multiply two numbers using DLL
int multiplication(Dlist *tail1, Dlist *tail2,
                   Dlist **head_res, Dlist **tail_res)
{
    // r1 stores the accumulated multiplication result
    Dlist *r1_head = NULL;   // Head pointer of accumulated result
    Dlist *r1_tail = NULL;   // Tail pointer of accumulated result

    // r2 stores the current partial product
    Dlist *r2_head = NULL;   // Head pointer of current partial product
    Dlist *r2_tail = NULL;   // Tail pointer of current partial product

    // r3 stores the result of adding r1 and r2
    Dlist *r3_head = NULL;   // Head pointer of addition result
    Dlist *r3_tail = NULL;   // Tail pointer of addition result

    // Both partial products contain positive magnitudes
    int add_sign = 1;        // Stores the sign returned by addition()

    // Start traversing the second number from its tail
    Dlist *t2 = tail2;

    int zeros = 0;           // Counts positional zeros to append

    *head_res = NULL;         // Initialize final result head to NULL
    *tail_res = NULL;         // Initialize final result tail to NULL

    // Traverse every digit of the second number
    while (t2 != NULL)
    {
        // Multiply the first number by the current digit of the second number
        if (multiply_digit(tail1, t2->data, zeros,
                           &r2_head, &r2_tail) == FAILURE)
        {
            // Free accumulated result if multiplication fails
            free_list(&r1_head, &r1_tail);

            // Free current partial product if multiplication fails
            free_list(&r2_head, &r2_tail);

            // Free addition result if any nodes exist
            free_list(&r3_head, &r3_tail);

            return FAILURE;  // Return failure to the calling function
        }

        // Check whether this is the first partial product
        if (r1_head == NULL)
        {
            // Transfer the current partial product to r1
            r1_head = r2_head;

            // Transfer its tail pointer to r1
            r1_tail = r2_tail;

            // Reset r2 pointers because ownership moved to r1
            r2_head = NULL;
            r2_tail = NULL;
        }
        else
        {
            // Add accumulated result and current partial product
            // Both numbers are positive magnitudes, so signs are +1 and +1
            if (addition(r1_head, r1_tail,
                         r2_head, r2_tail,
                         &r3_head, &r3_tail,
                         1, 1, &add_sign) == FAILURE)
            {
                // Free accumulated result if addition fails
                free_list(&r1_head, &r1_tail);

                // Free current partial product if addition fails
                free_list(&r2_head, &r2_tail);

                // Free addition result if any nodes exist
                free_list(&r3_head, &r3_tail);

                return FAILURE;  // Return failure to the calling function
            }

            // Free the old accumulated result
            free_list(&r1_head, &r1_tail);

            // Free the current partial product
            free_list(&r2_head, &r2_tail);

            // Transfer addition result head to accumulated result
            r1_head = r3_head;

            // Transfer addition result tail to accumulated result
            r1_tail = r3_tail;

            // Reset r3 pointers because ownership moved to r1
            r3_head = NULL;
            r3_tail = NULL;
        }

        // Move to the previous digit of the second number
        t2 = t2->prev;

        // Increase positional zeros for the next partial product
        zeros++;
    }

    // Transfer the final accumulated result to the output pointers
    *head_res = r1_head;
    *tail_res = r1_tail;

    return SUCCESS;          // Return success after multiplication
}
