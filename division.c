/*******************************************************************************************************************************************************************
*Title			: Division
*Description		: This function performs division of two given large numbers and store the result in the resultant list.
*Prototype		: int division(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR);
*Input Parameters	: head1: Pointer to the first node of the first double linked list.
            : tail1: Pointer to the last node of the first double linked list.
            : head2: Pointer to the first node of the second double linked list.
            : tail2: Pointer to the last node of the second double linked list.
            : headR: Pointer to the first node of the resultant double linked list.
            : tailR: Pointer to the last node of the resultant double linked list.
*Output			: Status (SUCCESS / FAILURE)
*******************************************************************************************************************************************************************/
#include "apc.h"

int division(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR)
{
    // Division by zero check
    if (*head2 == NULL || is_zero(*head2))
        return FAILURE;

    // Temporary lists for intermediate steps
    Dlist *head3 = NULL, *tail3 = NULL;
    Dlist *h_rem = NULL, *t_rem = NULL;
    Dlist *h_Result = NULL, *t_Result = NULL;

    Dlist *t1 = *head1; // Pointer for traversing dividend
    int count = 0, cmp;

    // while(t1 && check_operands(&head3, &tail3, head2, tail2) == 2)
    // {
    //     insert_at_last(&head3, &tail3, t1->data);
    //     t1 = t1->next;
    // }

    // Loop through each digit of the dividend
    while (t1 != NULL)
    {
        count = 0;

        // Bring down digits from dividend until head3 >= divisor
        while ((check_operands(&head3, &tail3, head2, tail2) == 2) && t1)
        {
            insert_at_last(&head3, &tail3, t1->data);
            t1 = t1->next;
        }

        // To remove leading zero from the dividend
        while (head3 && head3->data == 0 && head3->next)
        {
            Dlist *temp = head3;
            head3 = head3->next;
            head3->prev = NULL;
            free(temp);
        }

        // To subtract the divisor repeatedly until the dividend < divisor
        while ((check_operands(&head3, &tail3, head2, tail2)) != 2)
        {
            subtraction(&head3, &tail3, head2, tail2, &h_rem, &t_rem);
            // print_list(head3, tail3);
            // printf(" - ");
            // print_list(*head2, *tail2);
            // printf("\n");
            delete_list(&head3, &tail3);
            // printf("------> ");
            // print_list(h_rem, t_rem);
            // remove zeros

            // Remove leading zeros from remainder
            while (h_rem && h_rem->data == 0 && h_rem->next)
            {
                Dlist *temp = h_rem;
                h_rem = h_rem->next;
                h_rem->prev = NULL;
                free(temp);
            }

            // Update current partial dividend to remainder
            head3 = h_rem;
            tail3 = t_rem;
            h_rem = t_rem = NULL;
            count++;
        }

        insert_at_last(&h_Result, &t_Result, count);
        count = 0;
    }

    // print_list(h_Result, t_Result);

    // Remove leading zeros from the final quotient
    while (h_Result && h_Result->data == 0 && h_Result->next)
    {
        Dlist *temp = h_Result;
        h_Result = h_Result->next;
        h_Result->prev = NULL;
        free(temp);
    }

    // Assign final quotient list to result pointers
    *headR = h_Result;
    *tailR = t_Result;

    // Clean up temporary lists
    delete_list(&head3, &tail3);
    delete_list(&h_rem, &t_rem);

    return SUCCESS;
}
