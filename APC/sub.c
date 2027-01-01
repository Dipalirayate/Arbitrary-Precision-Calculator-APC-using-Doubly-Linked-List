#include<stdio.h>
#include<stdlib.h>
#include "sub.h"
#include "common.h"

// int compare_lists(Dlist *head1, Dlist *head2)
// {
//     int size1 = 0;      //stores the number of nodes in the first linked list
//     int size2 = 0;      // store the number of nodes in the second linked list

//     Dlist *temp1 = head1;     //temporary pointer to traverse the first list
//     Dlist *temp2 = head2;     //temporary pointer to traverse the second list

//     // Count the number of nodes in the first linked list
//     while(temp1 != NULL)     
//     {
//         size1++;            // Increment the size of the first list
//         temp1 = temp1->next;       //move to the next node
//     }

//     // Count the number of nodes in the second linked list
//     while(temp2 != NULL)
//     {
//         size2++;
//         temp2 = temp2->next;   //move to the next node
//     }

//     //check whether the first number has more digit
//     if(size1 > size2)
//     {
//         return 1;   // First number is greater
//     }

//     // Check whether the second number has more digits
//     else if(size1 < size2)
//     {
//         return -1; // Second number is greater
//     }

//     // If both numbers have the same number of digits
//     else
//     {
//         temp1 = head1;
//         temp2 = head2;

//         // Compare corresponding digits from left to right
//     while(temp1 != NULL && temp2 != NULL)
//     {
//         // Check whether the first number's current digit is greater
//         if(temp1->data > temp2->data)
//         {
//             return 1;
//         }

//         // Check whether the second number's current digit is greater
//         else if(temp1->data < temp2->data)
//         {
//             return -1;
//         }

//         // If both digits are equal, move to the next nodes
//         temp1 = temp1->next;
//         temp2 = temp2->next;
        
//     }
//      return 0;    //both numbers are equal
//     }
// }

// Function to perform subtraction of two numbers
int subtraction(Dlist *head1, Dlist *tail1, 
                Dlist *head2, Dlist *tail2,
                Dlist **head_res, Dlist **tail_res,
                 int *sign)
{
    int res;
    int borrow = 0;  // Stores borrow from the previous digit
    int cmp;          // Stores the comparison result of both numbers

 
    Dlist *T1 = tail1;       // Temporary pointer to the last digit of first number
    Dlist *T2 = tail2;       // Temporary pointer to the last digit of second number

    cmp = compare_lists(head1, head2);     // Compare both numbers to find the greater number
    // If both numbers are equal
    if(cmp == 0)
    {
        *sign = 1;    // Set the result sign as positive

        // Insert 0 into the result list because both numbers are equal
        if(insert_first(head_res, tail_res, 0)==FAILURE)
        {
            return FAILURE;             // Return failure if memory allocation fails
        }
        return SUCCESS;      // Return success because the result is zero
    }

    // If the first number is smaller than the second number
    else if(cmp < 0)
    {
        *sign = -1;        // Set the result sign as negative
        Dlist *temp;       // Temporary pointer used to swap T1 and T2
        
        temp = T1;        //store T1 in temp
        T1 = T2;          //move T1 point to the second number
        T2 = temp;        //make T2 points 
    }
    else
    {
         *sign = 1;          // Set the result sign as positive
    } 
     // Perform subtraction from right to left
    while(T1 != NULL)
    {
        // Subtract the previous borrow from the current digit
        res = T1->data - borrow;

        // If the second number still has digits
        if(T2 != NULL)
        {
            // Check whether borrowing is required
            if(res < T2->data)
            {
                res = res + 10;
                borrow = 1;
            }
            else
            {
                borrow = 0;
            }

            // Subtract the second number's current digit
            res = res - T2->data;

            // Move to the previous digit of the second number
            T2 = T2->prev;
        }
        else
        {
            // If the second number has no more digits,
            // handle any remaining borrow
            if(res < 0)
            {
                res = res + 10;
                borrow = 1;
            }
            else
            {
                borrow = 0;
            }
        }

        // Insert the calculated digit at the beginning of result list
        if(insert_first(head_res, tail_res, res) == FAILURE)
            return FAILURE;

        // Move to the previous digit of the first number
        T1 = T1->prev;
    }

    // Remove unnecessary leading zeros from the result
    while(*head_res != NULL &&
          (*head_res)->data == 0 &&
          (*head_res)->next != NULL)
    {
        Dlist *temp = *head_res;

        // Move head to the next node
        *head_res = (*head_res)->next;

        // Update the new head's previous pointer
        (*head_res)->prev = NULL;

        // Free the old head node
        free(temp);
    }

    return SUCCESS;
}




 