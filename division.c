/*
Name  : Dineshkumar R
Date  : 15/10/2025
Title : APC - Arbitary Precision Calculator
*/
#include "apc.h"

int insert_at_last(Dlist **head, Dlist **tail, int data)
{
    Dlist *new_node = (Dlist *)malloc(sizeof(Dlist));
    if (new_node == NULL)
        return FAILURE;

    new_node->data = data;
    new_node->prev = NULL;
    new_node->next = NULL;

    if (*head == NULL)
    {
        *head = *tail = new_node;
    }
    else
    {
        (*tail)->next = new_node;
        new_node->prev = *tail;
        *tail = new_node;
    }

    return SUCCESS;
}

/* Division of two large numbers with decimal precision */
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

    /* Create temporary copies with absolute values */
    Dlist *num1_head = NULL, *num1_tail = NULL;
    Dlist *num2_head = NULL, *num2_tail = NULL;

    /* Copy dividend with absolute value */
    Dlist *current = *head1;
    while (current != NULL)
    {
        insert_at_last(&num1_head, &num1_tail, abs(current->data));
        current = current->next;
    }

    /* Copy divisor with absolute value */
    current = *head2;
    while (current != NULL)
    {
        insert_at_last(&num2_head, &num2_tail, abs(current->data));
        current = current->next;
    }

    /* Initialize result as empty */
    *headR = *tailR = NULL;

    /* Initialize remainder as zero */
    Dlist *remainder_head = NULL, *remainder_tail = NULL;
    insert_at_last(&remainder_head, &remainder_tail, 0);

    /* Perform integer division part */
    current = num1_head;
    int decimal_point_added = 0;
    int decimal_places_calculated = 0;
    const int MAX_DECIMAL_PLACES = 20; /* You can adjust this */

    while (current != NULL || (decimal_places_calculated < MAX_DECIMAL_PLACES && !is_zero(remainder_head)))
    {
        /* If we've processed all integer digits and need decimals */
        if (current == NULL && !decimal_point_added)
        {
            /* Add decimal point to result */
            Dlist *decimal_node = (Dlist *)malloc(sizeof(Dlist));
            if (decimal_node == NULL) return FAILURE;
            decimal_node->data = -1; /* Special value for decimal point */
            decimal_node->prev = NULL;
            decimal_node->next = NULL;

            if (*headR == NULL)
            {
                *headR = *tailR = decimal_node;
            }
            else
            {
                (*tailR)->next = decimal_node;
                decimal_node->prev = *tailR;
                *tailR = decimal_node;
            }
            decimal_point_added = 1;

            /* Add zero to remainder to start decimal division */
            insert_at_last(&remainder_head, &remainder_tail, 0);
        }
        else if (current != NULL)
        {
            /* Add current digit to remainder (for integer part) */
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

            current = current->next;
        }
        else
        {
            /* For decimal places, add zero to remainder */
            insert_at_last(&remainder_head, &remainder_tail, 0);
            decimal_places_calculated++;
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

        while (compare_lists(remainder_head, num2_head) >= 0)
        {
            /* Subtract divisor from remainder */
            Dlist *sub_result_head = NULL, *sub_result_tail = NULL;
            subtraction(&remainder_head, &remainder_tail, &num2_head, &num2_tail, &sub_result_head, &sub_result_tail);

            /* Replace remainder with subtraction result */
            delete_list(&remainder_head, &remainder_tail);
            remainder_head = sub_result_head;
            remainder_tail = sub_result_tail;

            quotient_digit++;
        }

        /* Add quotient digit to result */
        if (quotient_digit > 0 || *headR != NULL)
        {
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
        }
    }

    /* If result is empty (division resulted in zero), add zero */
    if (*headR == NULL)
    {
        insert_at_last(headR, tailR, 0);
    }

    /* Apply sign to the first digit */
    if (sign == -1 && (*headR)->data != -1) /* Don't apply sign to decimal point */
    {
        if ((*headR)->data == -1 && (*headR)->next != NULL)
        {
            /* If first node is decimal point, apply sign to next node */
            (*headR)->next->data = -(*headR)->next->data;
        }
        else if ((*headR)->data != -1)
        {
            (*headR)->data = -(*headR)->data;
        }
    }

    /* Clean up */
    delete_list(&num1_head, &num1_tail);
    delete_list(&num2_head, &num2_tail);
    delete_list(&remainder_head, &remainder_tail);

    return SUCCESS;
}


