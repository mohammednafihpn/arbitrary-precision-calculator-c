#include "apc.h"

// Function definitions
int cla_validation(int argc, char *argv[])
{
    // 1. Check argument count
    if(argc != 4)
    {
        return FAILURE;
    }

    // 2. Validate operator
    if(strlen(argv[2]) != 1)
    {
        return FAILURE;
    }

    char op = argv[2][0];
    if (op != '+' && op != '-' && op != 'x' && op != 'X' && op != '/' && op != '%' && op != '^')
    {
        return FAILURE;
    }
    
    // 3. Validate digits in operand 1
    int i = (argv[1][0] == '-' || argv[1][0] == '+') ? 1 : 0;
    if(argv[1][i] == '\0')
    {
        return FAILURE;
    }
    while(argv[1][i] != '\0')
    {
        if(argv[1][i] < '0' || argv[1][i] > '9')
        {
            return FAILURE;
        }
        i++;
    }

    // 4. Validate digits in operand 2
    i = (argv[3][0] == '-' || argv[3][0] == '+') ? 1 : 0;
    if(argv[3][i] == '\0')
    {
        return FAILURE;
    }
    while(argv[3][i] != '\0')
    {
        if(argv[3][i] < '0' || argv[3][i] > '9')
        {
            return FAILURE;
        }
        i++;
    }

    return SUCCESS;
}


int insert_last(node **head, node **tail, int data)
{
    node *new = malloc(sizeof(node));
    if(new == NULL)
    {
        return FAILURE;
    }

    new->data = data;
    new->next = NULL;
    new->prev = *tail;

    if(*head == NULL)
    {
        *head = new;
        *tail = new;
    }
    else
    {
        (*tail)->next = new;
        *tail = new;
    }

    return SUCCESS;
}

void create_list(char *opr, node **head, node **tail)
{
    int i = (opr[0] == '-' || opr[0] == '+') ? 1 : 0;
    for(;opr[i] != '\0';i++)
    {
        int digit = opr[i] - '0';
        insert_last(head,tail,digit);
    }

}

void remove_pre_zeros(node **head)
{
    while(*head != NULL && (*head)->data == 0 && (*head)->next != NULL)
    {
        node *temp = *head;
        *head = (*head)->next;
        (*head)->prev = NULL;
        free(temp);
    }
}

void print_list(node *head)
{
    if(head == NULL)
    {
        printf("List is Empty\n");
        return;
    }

    node *temp = head;
    while(temp != NULL)
    {
        printf("%d", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

int insert_first(node **head, node **tail, int data)
{
    node *new  = malloc(sizeof(node));
    if(new == NULL)
    {
        return FAILURE;
    }

    new->data = data;
    new -> prev = NULL;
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


int compare_list(node *head1, node *head2)
{
    int len1 = list_len(head1);
    int len2 = list_len(head2);

    if(len1 > len2)
    {
        return OPERAND1;
    }
    
    if(len2 > len1)
    {
        return OPERAND2;
    }

    node *t1 = head1;
    node *t2 = head2;

    while(t1 != NULL && t2 != NULL)
    {
        if(t1->data > t2->data)
        {
            return OPERAND1;
        }
        else if(t2->data > t1->data)
        {
            return OPERAND2;
        }
        t1 = t1->next;
        t2 = t2->next;
    }
    return SAME;
}

int list_len(node *head)
{
    int len = 0;
    while(head != NULL)
    {
        len++;
        head = head->next;

    }
    return len;
}


int delete_list(node **head, node **tail)
{
    if(*head == NULL)
    {
        return FAILURE;
    }

    node *temp = *head;
    while(temp != NULL)
    {
        node *next_node = temp->next;
        free(temp);
        temp = next_node;
    }

    *head = NULL;
    *tail = NULL;

    return SUCCESS;
}

void copy_list(node *head, node **headC, node **tailC)
{
    node *temp = head;
    while (temp != NULL)
    {
        insert_last(headC, tailC, temp->data);
        temp = temp->next;
    }
}

void print_list_no_newline(node *head)
{
    if(head == NULL)
    {
        return;
    }

    node *temp = head;
    while(temp != NULL)
    {
        printf("%d", temp->data);
        temp = temp->next;
    }
}