/*
Name  : Dineshkumar R
Date  : 15/10/2025
Title : APC - Arbitary Precision Calculator
*/
#include "apc.h"

int main(int argc, char *argv[])
{
    /* Validate command line arguments */
    if (argc != 4)
    {
        printf("Usage: %s <operand1> <operator> <operand2>\n", argv[0]);
        printf("Operators: +, -, *, /\n");
        return FAILURE;
    }

    /* Validate operator */
    char operator = argv[2][0];
    if (strlen(argv[2]) != 1 || (operator != '+' && operator != '-' && operator != '*' && operator != '/'))
    {
        printf("Error: Invalid operator. Use +, -, *, or /\n");
        return FAILURE;
    }

    /* Validate operands */
    for (int i = 0; i < strlen(argv[1]); i++)
    {
        if (!isdigit(argv[1][i]) && !(i == 0 && argv[1][i] == '-'))
        {
            printf("Error: Operand 1 contains invalid characters\n");
            return FAILURE;
        }
    }
    for (int i = 0; i < strlen(argv[3]); i++)
    {
        if (!isdigit(argv[3][i]) && !(i == 0 && argv[3][i] == '-'))
        {
            printf("Error: Operand 2 contains invalid characters\n");
            return FAILURE;
        }
    }

    /* Declare the pointers */
    Dlist *head1 = NULL, *tail1 = NULL;
    Dlist *head2 = NULL, *tail2 = NULL;
    Dlist *headR = NULL, *tailR = NULL;

    /* Store operands into linked lists */
    digit_to_list(&head1, &tail1, argv[1]);
    digit_to_list(&head2, &tail2, argv[3]);

    printf("Operand 1: ");
    print_list(head1);
    printf("Operand 2: ");
    print_list(head2);
    printf("Operator: %c\n", operator);
    printf("Result: ");

    int result = SUCCESS;

    switch (operator)
    {
        case '+':
            result = addition(&head1, &tail1, &head2, &tail2, &headR, &tailR);
            break;
        case '-':
            result = subtraction(&head1, &tail1, &head2, &tail2, &headR, &tailR);
            break;
        case '*':
            result = multiplication(&head1, &tail1, &head2, &tail2, &headR, &tailR);
            break;
        case '/':
            result = division(&head1, &tail1, &head2, &tail2, &headR, &tailR);
            break;
        default:
            printf("Invalid Input. Try again...\n");
            result = FAILURE;
    }

    if (result == SUCCESS)
    {
        print_list(headR);
    }

    /* Free allocated memory */
    delete_list(&head1, &tail1);
    delete_list(&head2, &tail2);
    delete_list(&headR, &tailR);

    return result;
}
