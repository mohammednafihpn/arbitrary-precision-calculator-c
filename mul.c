#include "apc.h"

void mul_single_digit(node *tail1, int digit, node **headR2, node **tailR2)
{
    node *temp = tail1;
    int carry = 0;

    while(temp != NULL)
    {
        int prod = (temp->data*digit)+carry;
        carry = prod/10;
        int d = prod % 10;

        // Save 'd' into headR2 using insert_first
        insert_first(headR2, tailR2, d);

        // Move to previous digit of Num1
        temp = temp->prev;
    }

    // If carry is still left after loop, insert carry as well
    if (carry > 0)
    {
        insert_first(headR2, tailR2, carry);
    }
}
void multiplication( node *tail1, node *tail2, node **headR, node **tailR)
{
    int shift = 0;
    while(tail2 != NULL)
    {
        node *headR2 = NULL;
        node *tailR2 = NULL;

        // Append 'shift' number of positional zeros
        for(int i =0;i<shift;i++)
        {
            insert_last(&headR2, &tailR2, 0);
        }

        // Multiply tail1 with current digit of tail2
        mul_single_digit(tail1, tail2->data, &headR2, &tailR2);

        // Copy current result to temp list 1
        node *headR1 = *headR;
        node *tailR1 = *tailR;

        *headR = NULL;
        *tailR = NULL;

        // Add partial product to main result
        addition(tailR1, tailR2, headR, tailR);

        // Free temporary intermediate lists completely
        delete_list(&headR1, &tailR1);
        delete_list(&headR2, &tailR2);


        shift++;
        tail2 = tail2->prev;

    }
    remove_pre_zeros(headR);
}
