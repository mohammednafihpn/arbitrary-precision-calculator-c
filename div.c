#include "apc.h"

void division(node *head1, node *tail1, node *head2, node *tail2, node **headR, node **tailR)
{

    // 1. Division by zero check
    if(head2->data == 0 && head2->next == NULL)
    {
        printf("Error: Division by zero\n");
        return;
    }

    // 2. Zero numerator check
    if(head1->data == 0 && head1->next == NULL)
    {
        insert_first(headR, tailR, 0);
        return;
    }

    // 3. Duplicate head1/tail1 so original operands remain untouched
    node *head1_copy = NULL;
    node *tail1_copy = NULL;
    copy_list(head1, &head1_copy, &tail1_copy);

    unsigned long long count = 0;

    // 4. Repeated subtraction for integer quotient
    while(compare_list(head1_copy, head2) != OPERAND2)
    {
        node *head_sub = NULL, *tail_sub = NULL;

        subtraction(head1_copy, tail1_copy, head2, tail2, &head_sub, &tail_sub);

        // Delete previous copy before replacing it with subtraction result
        delete_list(&head1_copy, &tail1_copy);

    
        head1_copy = head_sub;
        tail1_copy = tail_sub;
        remove_pre_zeros(&head1_copy);

        count++;

    }

    // Store integer quotient in result list
    if(count == 0)
    {
        insert_last(headR, tailR, 0);
    }
    else
    {
        unsigned long long temp_count = count;
        while(temp_count > 0)
        {
            int digit = temp_count % 10;
            insert_first(headR, tailR, digit);
            temp_count /= 10;
        }
    }

    // Print integer quotient WITHOUT a newline
    print_list_no_newline(*headR);

    // 5. Decimal Calculation (if remainder exists)
    if(head1_copy != NULL && !(head1_copy->data == 0 && head1_copy->next == NULL))
    {
        printf(".");    // Print decimal separator

        int precision = 20; // Number of decimal places
        for(int i = 0;i<precision;i++)
        {
            if(head1_copy == NULL || (head1_copy->data == 0 && head1_copy->next == NULL))
            {
                break;  // Exit if remainder becomes 0
            }

            // Multiply remainder by 10 (append 0 at tail)
            insert_last(&head1_copy, &tail1_copy, 0);
            remove_pre_zeros(&head1_copy);

            int dec_digit = 0;
            while(compare_list(head1_copy,head2) != OPERAND2)
            {
                node *head_sub = NULL;
                node *tail_sub = NULL;

                subtraction(head1_copy, tail1_copy, head2, tail2, &head_sub, &tail_sub);

                delete_list(&head1_copy, &tail1_copy);

                head1_copy = head_sub;
                tail1_copy = tail_sub;
                remove_pre_zeros(&head1_copy);

                dec_digit++;
            }
            printf("%d", dec_digit);
        }
    }

    printf("\n");
    delete_list(&head1_copy, &tail1_copy);
}
