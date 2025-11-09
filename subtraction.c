/*******************************************************************************************************************************************************************
*Title			: Subtraction
*Description		: This function performs subtraction of two given large numbers and store the result in the resultant list.
*Prototype		: int subtraction(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR);
*Input Parameters	: head1: Pointer to the first node of the first double linked list.
			: tail1: Pointer to the last node of the first double linked list.
			: head2: Pointer to the first node of the second double linked list.
			: tail2: Pointer to the last node of the second double linked list.
			: headR: Pointer to the first node of the resultant double linked list.
			: tailR: Pointer to the last node of the resultant double linked list.
*Output			: Status (SUCCESS / FAILURE)
*******************************************************************************************************************************************************************/
#include "apc.h"

int subtraction(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR)
{
	/* Definition goes here */
	Dlist *t1, *t2;

	// to find which operand is larger using check_operand function
	int a = check_operands(head1, tail1, head2, tail2);
	if(a == 2)   // If operand2 > operand1
	{
		t1 = *tail2;
		t2 = *tail1;
	}
	else    // If operand1 >= operand2
	{
		t1 = *tail1;
		t2 = *tail2;
	}

	int borrow = 0;
	int num1, num2;

	*headR = NULL;   // Initialize result list as empty

	// Perform digit-by-digit subtraction from least significant side
	while(t1 || t2)
	{
		// If one number is shorter, use 0 for missing digits
		if(t1 == NULL)
			num1 = 0;
		else
			num1 = t1 -> data;

		if(t2 == NULL)
			num2 = 0;
		else
			num2 = t2 -> data;

		// Handle borrow if previously set
		if(borrow)
		{
			num1 = num1 - 1;
			borrow = 0;
		}
		// If current digit of minuend < subtrahend, borrow from next higher digit
		if(num1 < num2)
		{
			num1 = num1 + 10;
			borrow = 1;
		}

		// Allocate new node for current result digit
		Dlist *new = malloc(sizeof(Dlist));
		if(new == NULL)
		{
			printf("Memory allocation failed\n");
			return FAILURE;
		}
		
		new -> data = num1 - num2;
		new -> prev = NULL;
		new -> next = NULL;

		// Insert the new node at the beginning of the result list 
		if(*headR == NULL)
			*headR = *tailR = new;
		else
		{
			(*headR) -> prev = new;
			new -> next = *headR;
			*headR = new;
		}

		// Move to next higher digits (towards head)
		if(t1)
		t1 = t1 -> prev;
		if(t2)
		t2 = t2 -> prev;
	}

	// Remove leading zeros
	while (*headR && (*headR)->data == 0 && (*headR)->next)
	{
    	Dlist *temp = *headR;
    	*headR = (*headR)->next;
    	(*headR)->prev = NULL;
    	free(temp);
	}

	// Adjust tail pointer to the end of the resultant list
	*tailR = *headR;
    if(*headR != NULL)
    {
        while((*tailR)->next != NULL)
            *tailR = (*tailR)->next;
    }
	
	return SUCCESS;
}
