#include "apc.h"

void addition(node *tail1, node *tail2, node **headR, node **tailR)
{

    int carry = 0;
    while(tail1 != NULL || tail2 != NULL || carry != 0)
    {
        int val1 = 0,val2 = 0;
        if(tail1 != NULL)
        {
            val1 = tail1->data;
        }
        if(tail2 != NULL)
        {
            val2 = tail2->data; 
        }

        int sum = val1+val2+carry;
        carry = sum/10;
        int digit = sum % 10;

        insert_first(headR, tailR, digit);

        if(tail1 != NULL)
        {
            tail1 = tail1->prev;
        }

        if(tail2 != NULL)
        {
            tail2 = tail2->prev;
        }
    }
}
