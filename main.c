/**************************************************************************************************************************************************************
 *Title		: main function(Driver function)
 *Description	: This function is used as the driver function for the all the functions
 ***************************************************************************************************************************************************************/
#include "apc.h"

int main(int argc, char *argv[])
{
    /* Declare the pointers */
    /* Initialize the pointers */
    Dlist *head1, *tail1, *head2, *tail2, *headR, *tailR;
	head1 = tail1 = head2 = tail2 = headR = tailR = NULL;
    char operator;
	int sign1 = 1, sign2 = 1;

	// Validate the number of command-line arguments
	if(argc != 4)
    {
        printf("Usage:\n");
        printf("./a.out <num1> <Operator> <num2>\n");
        printf("Note: For multiplication, use x (to avoid shell expansion)\n");
        return FAILURE;
    }

	//Validate operands and operator
    if(validate(argv) == FAILURE)
    {
        return FAILURE;
    }

    // printf("Validation successful!\n");

	// Identify signs for both operands
	if(argv[1][0] == '-')
		sign1 = -1;
	else if(argv[1][0] == '+')
		sign1 = 1;

	if(argv[3][0] == '-')
		sign2 = -1;
	else if(argv[3][0] == '+')
		sign2 = 1;
	// To create Operand1 linked list
	if(create_list(&head1, &tail1, argv[1]) == FAILURE)
    {
        printf("Creating num1 linked list is failed\n");
        return FAILURE;
    }

	// To Create Operand2 linked list
	if(create_list(&head2, &tail2, argv[3]) == FAILURE)
    {
        printf("Creating num2 linked list is failed\n");
        return FAILURE;
    }

	// Handle multiplication symbol variations
	if((argv[2][0] == 'x') || (argv[2][0]) == 'X')
		operator = '*';
	else
		operator = argv[2][0];
	
	// result sign for the operation
	int result_sign = check_signness(head1, tail1, sign1, head2, tail2, sign2,&operator);

	if(result_sign == -1)
	{

	}
	else if (result_sign == 0) 
	{
		// Result is zero -> print and exit early
    	printf("0\n");
    	delete_list(&head1, &tail1);
    	delete_list(&head2, &tail2);
    	return SUCCESS;
	}
	else if(result_sign == -2)
	{
		// Invalid operation like division by zero
		printf("Invalis operation!\n");
		return FAILURE;
	}
	
    /* extract the operator */
    /* function to convert CLA to list */

	// Perform the required arithmetic operation based on operator
    switch (operator)
    {
	case '+':
	    /* call the function to perform the addition operation */
		if(addition(&head1, &tail1, &head2, &tail2, &headR, &tailR) == FAILURE)
		{
			printf("Addition Operation is Failed\n");
			return FAILURE;
		}
	    break;
	case '-':	
	    /* call the function to perform the subtraction operation */
		if(subtraction(&head1, &tail1, &head2, &tail2, &headR, &tailR) == FAILURE)
		{
			printf("Subtraction operation is failed\n");
			return FAILURE;
		}
	    break;
	case '*':	
	    /* call the function to perform the multiplication operation */
		if(multiplication(&head1, &tail1, &head2, &tail2, &headR, &tailR) == FAILURE)
		{
			printf("Multiplication operation is failed\n");
			return FAILURE;
		}
	    break;
	case '/':	
	    /* call the function to perform the division operation */
		if(division(&head1, &tail1, &head2, &tail2, &headR, &tailR) == FAILURE)
		{
			printf("Division operation is failed\n");
			return FAILURE;
		}
	    break;
	default:
	    printf("Invalid Input:-( Try again...\n");
		return FAILURE;
    }

	// To print the negative sign if result is negative
	if(result_sign == -1) 
	printf("-");

	// To display the final result
	print_list(headR, tailR);

	// Free all allocated lists
	delete_list(&head1, &tail1);
	delete_list(&head2, &tail2);
	delete_list(&headR, &tailR);

    return SUCCESS;
}
