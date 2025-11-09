#include "apc.h"

//To Validate operand
int validate_operand(char *str)
{
    int i = 0;
    // To skip the sign
    if(str[0] == '-' || str[0] == '+')
    i = 1;

    // Verify all remaining characters are digits
    for( ; str[i] != '\0'; i++)  // until null
    {
        if(!isdigit(str[i]))   // To check wheather it is an digit or not
        return FAILURE;
    }

    return SUCCESS;
}

//To Validate the operator and operands
int validate(char **argv)
{
    // validate operator
    if( !(strcmp(argv[2], "+") == 0 || strcmp(argv[2], "-" ) == 0 ||
          strcmp(argv[2], "X" ) == 0 || strcmp(argv[2], "x" ) == 0 ||
          strcmp(argv[2], "/" ) == 0) )
    {
        printf("Error: Invalid operator '%s'. Use +, -, x, /\n", argv[2]);
        return FAILURE;
    }

    // Validate operand1
    if(validate_operand(argv[1]) == FAILURE)   // calling validate_operand for operand1
    {
        printf("Operand1 must contain integers from 0 to 9\n");
        return FAILURE;
    }

    // Validate operand2
    if(validate_operand(argv[3]) == FAILURE)    // calling validate_operand for operand2
    {
        printf("Operand2 must contain integers from 0 to 9\n");
        return FAILURE;
    }

    return SUCCESS;
}

//To create the linked list
int create_list(Dlist **head, Dlist **tail, char *str)
{
    int i = 0;
     
    // To skip sign symbol
    if(str[0] == '-' || str[0] == '+')
    i = 1;

    for( ; str[i] != '\0'; i++)
    {
        Dlist *new = malloc(sizeof(Dlist));
        if(new == NULL)
        {
            printf("Memory allocation is failed\n");
            return FAILURE;
        }

        new -> data = str[i] - '0';
        new -> prev = NULL;
        new -> next = NULL;

        // insert node at the end
        if(*head == NULL)
        {
            *head = *tail = new;
        }
        else
        {
            new -> prev = *tail;
            (*tail) -> next = new; 
            *tail = new; 
        }
    }

    return SUCCESS;
}

int print_list(Dlist *head, Dlist *tail)
{
    if(head == NULL)
    {
        printf("List is empty\n");
        return FAILURE;
    }

    Dlist *temp = head;
    while(temp)
    {
        printf("%d", temp -> data);
        temp = temp -> next;
    }

    printf("\n");
    return SUCCESS;
}

int check_operands(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2)
{
    Dlist *t1 = *head1;
    Dlist *t2 = *head2;
    int count1 = 0, count2 = 0;

    // count digits of both operands
    while(t1)
    {
        count1++;
        t1 = t1 -> next;
    }
    while(t2)
    {
        count2++;
        t2 = t2 -> next;
    }

    // Compare based on length
    if(count1 > count2)
        return 1;
    else if(count1 < count2)
        return 2;
    else   // If equal length, compare digit by digit
    {
        t1 = *head1;
        t2 = *head2;
        while (t1 && t2)
        {
            if (t1->data > t2->data)
                return 1;
            else if (t1->data < t2->data)
                return 2;

            t1 = t1->next;
            t2 = t2->next;
        }

        return 3;
    }
    
}


int delete_list(Dlist **head, Dlist **tail)
{
    if(*head == NULL)
        return SUCCESS;

    while((*head) -> next)
    {
        *head = (*head) -> next;
        free((*head) -> prev);
    }
    free(*head);
    *head = *tail = NULL;
    return SUCCESS;
}


int insert_at_last(Dlist **head, Dlist **tail, int data)
{
    Dlist *new = malloc(sizeof(Dlist));
    if (new == NULL)
        return FAILURE;

    new->data = data;
    new->prev = NULL;
    new->next = NULL;

    if (*head == NULL)
    {
        *head = *tail = new;
    }
    else
    {
        new->prev = *tail;
        (*tail)->next = new;
        *tail = new;
    }

    return SUCCESS;
}

int is_zero(Dlist *head)
{
    if(head == NULL)
        return 1;

    Dlist *temp = head;
    while(temp)
    {
        if(temp -> data != 0)
            return 0;
        temp = temp -> next;
    }
    return 1;
}

int check_signness(Dlist *head1, Dlist *tail1, int sign1,
                   Dlist *head2, Dlist *tail2, int sign2, char *operator)
{
    int result_sign = 1;

    // Validate operator
    if (!(*operator == '+' || *operator == '-' || *operator == '*' || *operator == '/'))
    {
        printf("Invalid operator!\n");
        return -2;
    }

    /* ---------------- Addition ---------------- */
    if (*operator == '+')
    {
        if (sign1 == 1 && sign2 == 1)
        {
            // +A + +B = +(A + B)
            result_sign = 1;
        }
        else if (sign1 == 1 && sign2 == -1)
        {
            // +A + (-B) = A - B
            int cmp = check_operands(&head1, &tail1, &head2, &tail2);
            *operator = '-';
            if (cmp == 1) result_sign = 1;
            else if (cmp == 2) result_sign = -1;
            else return 0;
        }
        else if (sign1 == -1 && sign2 == 1)
        {
            // -A + +B = B - A
            int cmp = check_operands(&head1, &tail1, &head2, &tail2);
            *operator = '-';
            if (cmp == 1) result_sign = -1;
            else if (cmp == 2) result_sign = 1;
            else return 0;
        }
        else
        {
            // -A + -B = -(A + B)
            *operator = '+';
            result_sign = -1;
        }
    }

    /* ---------------- Subtraction ---------------- */
    else if (*operator == '-')
    {
        if (sign1 == 1 && sign2 == 1)
        {
            // +A - +B → compare magnitudes
            int cmp = check_operands(&head1, &tail1, &head2, &tail2);
            *operator = '-';
            if (cmp == 1) result_sign = 1;
            else if (cmp == 2) result_sign = -1;
            else return 0;
        }
        else if (sign1 == 1 && sign2 == -1)
        {
            // +A - (-B) = A + B
            *operator = '+';
            result_sign = 1;
        }
        else if (sign1 == -1 && sign2 == 1)
        {
            // -A - +B = -(A + B)
            *operator = '+';
            result_sign = -1;
        }
        else
        {
            // -A - (-B) = -A + B → subtraction
            int cmp = check_operands(&head1, &tail1, &head2, &tail2);
            *operator = '-';
            if (cmp == 1) result_sign = -1;
            else if (cmp == 2) result_sign = 1;
            else return 0;
        }
    }

    /* ---------------- Multiplication / Division ---------------- */
    else if (*operator == '*' || *operator == '/')
    {
        // sign = sign1 * sign2
        result_sign = sign1 * sign2;
    }

    return result_sign;
}
