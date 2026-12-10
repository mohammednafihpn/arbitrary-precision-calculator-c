#include "apc.h"

int main(int argc, char *argv[])
{
    node *head1 = NULL, *tail1 = NULL, *head2 = NULL, *tail2 = NULL, *headR = NULL, *tailR = NULL;

    // Validation
	if(cla_validation(argc,argv) == FAILURE)
	{
		printf("Error: Invalid Arguments\n");
		printf("Usuage: ./apc <num1> <operator> <num2>\n");
		return FAILURE;
	}

	//Extract signs of both numbers
	int sign1 = (argv[1][0] == '-') ? -1 : 1;
	int sign2 = (argv[3][0] == '-') ? -1 : 1;

    // Create 2 lists of operands
	create_list(argv[1],&head1,&tail1);
	create_list(argv[3],&head2,&tail2);

    // Remove pre zeros
	remove_pre_zeros(&head1);
	remove_pre_zeros(&head2);

	// Print loaded operands to verify
	printf("Operand 1: ");
	print_list(head1);
	printf("Operand 2: ");
	print_list(head2);

	//Perform Operation
	
    char oper = argv[2][0];
	printf("Result: ");
    switch(oper)
    {
	case '+':
		if(sign1 == 1 && sign2 ==1)
		{
	    	addition(tail1, tail2, &headR, &tailR);
		}
		else if(sign1 == -1 && sign2 == -1)
		{
			addition(tail1, tail2, &headR, &tailR);
			printf("-");
		}
		else if(sign1 == 1 && sign2 == -1)
		{
			subtraction(head1, tail1, head2, tail2, &headR, &tailR);
		}
		else if(sign1 == -1 && sign2 == 1)
		{
			subtraction(head2, tail2, head1, tail1, &headR, &tailR);
		}
		print_list(headR);
	    break;

	case '-':
		if(sign1 == 1 && sign2 ==1)
		{
	    	subtraction(head1, tail1, head2, tail2, &headR, &tailR);
		}
		else if(sign1 == -1 && sign2 == -1)
		{
			subtraction(head2, tail2, head1, tail1, &headR, &tailR);
		}
		else if(sign1 == 1 && sign2 == -1)
		{
			addition(tail1, tail2, &headR, &tailR);
		}
		else if(sign1 == -1 && sign2 == 1)
		{
			printf("-");
			addition(tail1, tail2, &headR, &tailR);
		}
		print_list(headR);
	    break;

	case 'x':
	case 'X':
		if (sign1 != sign2 && !(head1->data == 0 && head1->next == NULL) &&!(head2->data == 0 && head2->next == NULL))
        {
            printf("-");
        }
        multiplication( tail1, tail2, &headR, &tailR);
		print_list(headR);
	    break;

	case '/':
		if (sign1 != sign2 && !(head1->data == 0 && head1->next == NULL))
        {
            printf("-");
        }
        division(head1, tail1, head2, tail2, &headR, &tailR);
	    break;

	default:
	    printf("Invalid operator\n");
		delete_list(&head1, &tail1);
        delete_list(&head2, &tail2);
        return FAILURE;

    }

	delete_list(&head1, &tail1);
    delete_list(&head2, &tail2);
	delete_list(&headR, &tailR);

	return SUCCESS;
}

