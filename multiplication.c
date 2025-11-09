/*******************************************************************************************************************************************************************
*Title			: Multiplication
*Description		: This function performs multiplication of two given large numbers and store the result in the resultant list.
*Prototype		: int multiplication(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR);
*Input Parameters	: head1: Pointer to the first node of the first double linked list.
			: tail1: Pointer to the last node of the first double linked list.
			: head2: Pointer to the first node of the second double linked list.
			: tail2: Pointer to the last node of the second double linked list.
			: headR: Pointer to the first node of the resultant double linked list.
			: tailR: Pointer to the last node of the resultant double linked list.
*Output			: Status (SUCCESS / FAILURE)
*******************************************************************************************************************************************************************/
#include "apc.h"

int multiplication(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR)
{
	/* Definition goes here */

	// Variable initialization
	Dlist *t1 = *tail1;
	Dlist *t2 = *tail2;
	int carry = 0;
	int zero_count = 0, first_time = 1;

	// Temporary result lists
	Dlist *R1h = NULL, *R1t = NULL;
	Dlist *R2h = NULL, *R2t = NULL;
	Dlist *R3h = NULL, *R3t = NULL;

	// Traverse through each digit of second number
	while(t2)
	{
		carry = 0;
		t1 = *tail1;

		// Add trailing zeros to the partial product (depending on position of t2 digit)
		for(int i = 0; i < zero_count; i++)
		{
			Dlist *new = malloc(sizeof(Dlist));
			if(new == NULL)
			{
				printf("Memory allocation is failed\n");
				return FAILURE;
			}
			new -> data = 0;  // Append a zero
			new -> prev = R1t;
			new -> next = NULL;
			if(R1t)
				R1t -> next = new;
			else
				R1h = new;
			R1t = new;
		}

		// Multiply current t2 digit with all digits of t1
		while(t1)
		{
			int mul = (t1 -> data * t2 -> data) + carry;
			carry = mul / 10;
			int digit = mul % 10;

			// Create a new node for this digit in partial result
			Dlist *new = malloc(sizeof(Dlist));
			if(new == NULL)
			{
				printf("Memory allocation is failed for result\n");
				return FAILURE;
			}
			new -> data = digit;
			new -> next = NULL;
			new -> prev = NULL;
			
			// Insert at beginning of R1 list (to maintain correct order)
			if(R1h == NULL)
				R1h = R1t = new;
			else
			{
				new -> next = R1h;
				R1h -> prev = new;
				R1h = new;
			}

			t1 = t1 -> prev;  // Move to next digit (toward most significant)

		}

		// If any carry remains after last multiplication, add it as a new node
		if (carry)
        {
            Dlist *new = malloc(sizeof(Dlist));
            new->data = carry;
            new->prev = NULL;
            new->next = R1h;
            if (R1h)
                R1h->prev = new;
            else
                R1t = new;
            R1h = new;
        }

		// If this is the first partial product, store directly into R2
		if(first_time)
		{
			R2h = R1h;
			R2t = R1t;
			first_time = 0;
		}

		// Otherwise, add current partial product (R1) to existing total (R2)
		else
		{
			addition(&R1h, &R1t, &R2h, &R2t, &R3h, &R3t);   // Add both lists

			// Free memory of temporary lists after addition
			delete_list(&R1h, &R1t);
			delete_list(&R2h, &R2t);

			// Store new sum as R2 for next iteration
			R2h = R3h;
			R2t = R3t;
			R3h = R3t = NULL;
		}

			// Move to next digit of second number 
			t2 = t2 -> prev;
			zero_count++;
			R1h = R1t = NULL;
	}

	// Copy final result to output pointers
	*headR = R2h;
	*tailR = R2t;

	return SUCCESS;
}
