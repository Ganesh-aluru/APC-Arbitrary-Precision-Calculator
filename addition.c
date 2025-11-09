/*******************************************************************************************************************************************************************
*Title			: Addition
*Description		: This function performs addition of two given large numbers and store the result in the resultant list.
*Prototype		: int addition(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR);
*Input Parameters	: head1: Pointer to the first node of the first double linked list.
			: tail1: Pointer to the last node of the first double linked list.
			: head2: Pointer to the first node of the second double linked list.
			: tail2: Pointer to the last node of the second double linked list.
			: headR: Pointer to the first node of the resultant double linked list.
			: tailR: Pointer to the last node of the resultant double linked list.
*Output			: Status (SUCCESS / FAILURE)
*******************************************************************************************************************************************************************/
#include "apc.h"

int addition(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR)
{
	/* Definition goes here */
	Dlist *t1 = *tail1;  // Pointer to traverse first number from least significant digit
	Dlist *t2 = *tail2;   // Pointer to traverse second number from least significant digit
	int num1, num2, carry = 0;

    // Continue loop while there are digits left in either number or a carry to process
	while(t1 || t2 || carry)
	{
		// Extract current digits or use 0 if list is exhausted
		if(t1 == NULL)
			num1 = 0;
		else
		{
			num1 = t1 -> data;
		}

		if(t2 == NULL)
			num2 = 0;
		else
		{
			num2 = t2 -> data;
		}
			
		// Calculate sum and carry
		int sum = carry + num1 + num2;
		carry = sum / 10;
		int digit = sum % 10;

		// Create new node for the result digit
		Dlist *new = malloc(sizeof(Dlist));
		if(new == NULL)
		{
			printf("Memory allocation failed\n");
			return FAILURE;
		}

		new -> data = digit;
		new -> next = NULL;
		new -> prev = NULL;

		// Insert new digit at the beginning (head) of result list
		if(*headR == NULL)
		{
			*headR = *tailR = new;
		}	
		else
		{
			new -> next = *headR;
			(*headR) -> prev = new;
			*headR = new;
		}
		
        // Move to next higher digits
		if (t1)
            t1 = t1->prev;
        if (t2)
            t2 = t2->prev;
	}

	return SUCCESS;
}
