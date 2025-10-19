/*
Name  : Dineshkumar R
Date  : 15/10/2025
Title : APC - Arbitary Precision Calculator
*/
#include "apc.h"

/* Division of two large numbers (integer division) */
int division(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR)
{
    /* Check for division by zero */
    if (is_zero(*head2))
    {
        printf("Error: Division by zero\n");
        return FAILURE;
    }

    /* Handle signs */
    int sign = 1;
    if (((*head1)->data < 0) != ((*head2)->data < 0))
    {
        sign = -1;
    }

    /* Make both numbers positive for calculation */
    if ((*head1)->data < 0) (*head1)->data = -(*head1)->data;
    if ((*head2)->data < 0) (*head2)->data = -(*head2)->data;

    /* Initialize result as zero */
    Dlist *zero_node = (Dlist *)malloc(sizeof(Dlist));
    if (zero_node == NULL) return FAILURE;
    zero_node->data = 0;
    zero_node->prev = zero_node->next = NULL;
    *headR = *tailR = zero_node;

    /* Initialize remainder as zero */
    Dlist *remainder_head = NULL, *remainder_tail = NULL;
    zero_node = (Dlist *)malloc(sizeof(Dlist));
    if (zero_node == NULL) return FAILURE;
    zero_node->data = 0;
    zero_node->prev = zero_node->next = NULL;
    remainder_head = remainder_tail = zero_node;

    /* Perform division using long division method */
    Dlist *current = *head1;

    while (current != NULL)
    {
        /* Add current digit to remainder */
        Dlist *new_digit = (Dlist *)malloc(sizeof(Dlist));
        if (new_digit == NULL) return FAILURE;
        new_digit->data = current->data;
        new_digit->prev = NULL;
        new_digit->next = NULL;

        if (remainder_head == NULL)
        {
            remainder_head = remainder_tail = new_digit;
        }
        else
        {
            remainder_tail->next = new_digit;
            new_digit->prev = remainder_tail;
            remainder_tail = new_digit;
        }

        /* Remove leading zeros from remainder */
        while (remainder_head != NULL && remainder_head->data == 0 && remainder_head->next != NULL)
        {
            Dlist *temp = remainder_head;
            remainder_head = remainder_head->next;
            remainder_head->prev = NULL;
            free(temp);
        }

        /* Divide current remainder by divisor */
        int quotient_digit = 0;
        while (compare_lists(remainder_head, *head2) >= 0)
        {
            /* Subtract divisor from remainder */
            Dlist *sub_result_head = NULL, *sub_result_tail = NULL;
            subtraction(&remainder_head, &remainder_tail, head2, tail2, &sub_result_head, &sub_result_tail);

            /* Replace remainder with subtraction result */
            delete_list(&remainder_head, &remainder_tail);
            remainder_head = sub_result_head;
            remainder_tail = sub_result_tail;

            quotient_digit++;
        }

        /* Add quotient digit to result */
        Dlist *quotient_node = (Dlist *)malloc(sizeof(Dlist));
        if (quotient_node == NULL) return FAILURE;
        quotient_node->data = quotient_digit;
        quotient_node->prev = NULL;
        quotient_node->next = NULL;

        if (*headR == NULL)
        {
            *headR = *tailR = quotient_node;
        }
        else
        {
            (*tailR)->next = quotient_node;
            quotient_node->prev = *tailR;
            *tailR = quotient_node;
        }

        current = current->next;
    }

    /* Remove leading zeros from result */
    while (*headR != NULL && (*headR)->data == 0 && (*headR)->next != NULL)
    {
        Dlist *temp = *headR;
        *headR = (*headR)->next;
        (*headR)->prev = NULL;
        free(temp);
    }

    /* Apply sign */
    if (sign == -1 && *headR != NULL)
    {
        (*headR)->data = -(*headR)->data;
    }

    /* Clean up remainder */
    delete_list(&remainder_head, &remainder_tail);

    return SUCCESS;
}
