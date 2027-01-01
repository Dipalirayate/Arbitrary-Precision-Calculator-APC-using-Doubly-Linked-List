#include <stdio.h>       
#include <stdlib.h>      // For malloc()
#include "add.h"          // For addition function declaration
#include "sub.h"       // For subtraction function declaration
#include "common.h"      // For SUCCESS and FAILURE macros



// Function to add two numbers represented by doubly linked lists
int addition(Dlist *head1,Dlist *tail1,Dlist *head2, Dlist *tail2, Dlist **head_res, Dlist **tail_res, int sign1, int sign2, int *res_sign)
{
    int res;                             // Stores the sum of two digits and carry
    int carry = 0;
                          // Initially, carry is zero

    Dlist *T1=tail1; 
    Dlist *T2=tail2;                  
    
    if(sign1 == sign2)
    {
        *res_sign =sign1;
     

    while(T1 != NULL || T2 != NULL)      // Continue until both lists are completely traversed
    {
        res = 0;

        if(T1 != NULL)
        {
            res= res+T1->data;
        }
        if(T2 != NULL)
        {
            res= res+T2->data;
        }

        res=res+carry; 

        carry = 0;

        if(res>=10)
        {
            res = res%10;
            carry= 1;
        }

        if(insert_first(head_res, tail_res, res)==FAILURE)
        return FAILURE;
        //move backwards
        if(T1 != NULL)
        T1 = T1->prev;

        
        if(T2 != NULL)
        T2 = T2->prev;
    }

    //handle remaining carry
    if(carry == 1)         //any carry remaining
    {
        if(insert_first(head_res, tail_res,carry)==FAILURE)
        return FAILURE;
    }
    
    }
   // CASE 2: Both numbers have different signs
   else
   {
      if(sign1 == 1)
      {
        // Positive - Negative
         if(subtraction(head1, tail1, head2, tail2, head_res, tail_res, res_sign)==FAILURE)
         return FAILURE;
      }
      
      else                        // Executes when the first operand is negative
        {
            // Negative + Positive
            if(subtraction(head2, tail2, head1, tail1, // Subtracts the magnitude of the first number from the second
                           head_res, tail_res, res_sign) == FAILURE) // Passes result list addresses and result sign address
                return FAILURE;     // Returns failure if subtraction fails
        }
      
   }
   return SUCCESS;
}