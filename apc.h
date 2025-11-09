#ifndef APC_H
#define APC_H
#define SUCCESS 0
#define FAILURE -1

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

typedef int data_t;
typedef struct node
{
	struct node *prev;
	data_t data;
	struct node *next;
}Dlist;

/* Include the prototypes here */

// To validate the operator and opperands
int validate(char **argv);

// To create the linked list using insert_at_last
int create_list(Dlist **head, Dlist **tail, char *str);

// To do Addition Operation
int addition(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR);

// To print the linked list
int print_list(Dlist *head, Dlist *tail);

// To do subtraction operation
int subtraction(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR);

// To check which operand is great
int check_operands(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2);

//To do multiplication operation
int multiplication(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR);

// To delete list
int delete_list(Dlist **head, Dlist **tail);

// To do division operation
int division(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR);

// To insert data at last
int insert_at_last(Dlist **head, Dlist **tail, int data);

// To check the operation and signness
int check_signness(Dlist *head1, Dlist *tail1, int sign1,Dlist *head2, Dlist *tail2, int sign2, char *operator);

int is_zero(Dlist *head);

#endif
