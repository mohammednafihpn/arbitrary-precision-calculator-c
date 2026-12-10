#ifndef APC_H
#define APC_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>


#define SUCCESS		1
#define FAILURE		0

#define SAME		0
#define OPERAND1	1
#define OPERAND2	2

typedef struct node
{
    struct node *prev;
    int data;
    struct node *next;
}node;

// Math Operations
void addition(node *tail1, node *tail2, node **headR, node **tailR);
void subtraction(node *head1, node *tail1,node *head2, node *tail2, node **headR, node **tailR);
void multiplication(node *tail1, node *tail2, node **headR, node **tailR);
void division(node *head1, node *tail1, node *head2, node *tail2, node **headR, node **tailR);

// Validation & Parsing
int cla_validation(int argc, char *argv[]);
void create_list(char *opr, node **head, node **tail);

// List Operations
int insert_first(node **head, node **tail, int data);
int insert_last(node **head, node **tail, int data);
int delete_list(node **head, node **tail);
void copy_list(node *head, node **headC, node **tailC);
void print_list(node *head);
void print_list_no_newline(node *head);

// List Comparison & Optimization
int compare_list(node *head1, node *head2);
int list_len(node *head);
void remove_pre_zeros(node **head);



#endif
