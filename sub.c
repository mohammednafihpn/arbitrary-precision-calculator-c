#include "apc.h"

void subtraction(node *head1, node *tail1,node *head2, node *tail2, node **headR, node **tailR)
{

    int res = compare_list(head1, head2);
    
    if(res == SAME)
    {
        insert_first(headR, tailR, 0);
        return;
    }
    
    node *t1 = tail1;
    node *t2 = tail2;

    if(res == OPERAND1)
    {
        t1 = tail1;
        t2 = tail2;
    }

    if (res == OPERAND2)
    {
        t1 = tail2;
        t2 = tail1;
        printf("-");
    }
    

    int borrow = 0;
    while(t1 != NULL)
    {
        int val1 = t1->data;
        int val2 = (t2 != NULL) ? t2->data : 0;

        int diff = val1 - val2 - borrow;

        if(diff < 0)
        {
            diff = diff + 10;
            borrow = 1;
        }
        else
        {
            borrow = 0;
        }

        insert_first(headR, tailR, diff);

        t1 = t1->prev;
        if(t2 != NULL)
        {
            t2 = t2->prev;
        }  
    }

    remove_pre_zeros(headR);

}
