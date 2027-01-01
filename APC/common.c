#include <stdio.h>      // Header file for input and output functions
#include <stdlib.h>     // Header file for standard library functions
#include <limits.h>     // Header file for integer limits
#include "common.h"     // Includes function declarations and SUCCESS, FAILURE macros

int number_validate(const char *str)  // Function to validate whether the string contains only digits
{
    int i = 0;                        // Initialize index to 0

    if(str == NULL || str[0] == '\0') // Check whether string is NULL or empty
    {
        return FAILURE;               // Return FAILURE if string is NULL or empty
    }

    while(str[i] != '\0')             // Traverse the string until null character is found
    {
        if(str[i] < '0' || str[i] > '9') // Check whether character is outside the range 0 to 9
        {
            return FAILURE;           // Return FAILURE if character is not a digit
        }

        i++;                          // Move to the next character
    }

    return SUCCESS;                   // Return SUCCESS if all characters are digits
}


int my_atoi(const char *str, int *result) // Convert numeric string into integer
{
    int num = 0;       // Initialize variable to store converted number
    int i = 0;         // Initialize index to traverse the string

    if(number_validate(str) == FAILURE || result == NULL) // Check invalid string or NULL result pointer
    {
        return FAILURE;           // Return FAILURE if either condition is true
    }

    while(str[i] != '\0')         // Traverse the string until null character
    {
        int digit = str[i] - '0'; // Convert character digit into integer digit

        num = num * 10 + digit;   // Build the number by adding one digit at a time

        i++;                      // Move to the next character
    }

    *result = num;                 // Store the converted number at the address of result

    return SUCCESS;                // Return SUCCESS after conversion
}

int insert_first(Dlist **head, Dlist **tail, int data)
{
    Dlist *new = malloc(sizeof(Dlist));

    if(new == NULL)
    {
        return FAILURE;
    }

    new->data = data;
    new->prev = NULL;
    new->next = *head;

    if(*head == NULL)
    {
        *head = new;
        *tail = new;
    }
    else
    {
        (*head)->prev = new;
        *head = new;
    }

    return SUCCESS;
}


int insert_last(Dlist **head, Dlist **tail, int data)
{
    Dlist *new = malloc(sizeof(Dlist));
    if(new == NULL)
    {
        return FAILURE;
    }
    new->data = data;
    new->prev = *tail;    //Backward connection which is store in tail
    new->next = NULL;

    if(*head == NULL)
    {
        *head = new;
        *tail = new;

    }
    else
    {
        (*tail)->next = new;   //Accesses the next pointer of the last node.
        *tail=new;
    }
    return SUCCESS;
}

int compare_lists(Dlist *head1, Dlist *head2)
{
    int size1 = 0;      //stores the number of nodes in the first linked list 
    int size2 = 0;      // store the number of nodes in the second linked list

    Dlist *temp1 = head1;     //temporary pointer to traverse the first list
    Dlist *temp2 = head2;     //temporary pointer to traverse the second list

    // Count the number of nodes in the first linked list
    while(temp1 != NULL)     
    {
        size1++;            // Increment the size of the first list
        temp1 = temp1->next;       //move to the next node
    }

    // Count the number of nodes in the second linked list
    while(temp2 != NULL)
    {
        size2++;
        temp2 = temp2->next;   //move to the next node
    }

    //check whether the first number has more digit
    if(size1 > size2)
    {
        return 1;   // First number is greater
    }

    // Check whether the second number has more digits
    else if(size1 < size2)
    {
        return -1; // Second number is greater
    }

    // If both numbers have the same number of digits
    else
    {
        temp1 = head1;
        temp2 = head2;

        // Compare corresponding digits from left to right
    while(temp1 != NULL && temp2 != NULL)
    {
        // Check whether the first number's current digit is greater
        if(temp1->data > temp2->data)
        {
            return 1;
        }

        // Check whether the second number's current digit is greater
        else if(temp1->data < temp2->data)
        {
            return -1;
        }

        // If both digits are equal, move to the next nodes
        temp1 = temp1->next;
        temp2 = temp2->next;
        
    }
     return 0;    //both numbers are equal
    }
}


void list_print(Dlist *head)
{
    while(head != NULL)
    {
        printf("%d",head->data);
        head=head->next;
    }
}

