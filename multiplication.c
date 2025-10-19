/*
Name  : Dineshkumar R
Date  : 15/10/2025
Title : APC - Arbitary Precision Calculator
*/#include "apc.h"

/* Multiplication of two large numbers */
int multiplication(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR)
{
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

    /* Multiply using traditional method */
    int position = 0;
    Dlist *num2 = *tail2;

    while (num2 != NULL)
    {
        int digit2 = num2->data;
        Dlist *num1 = *tail1;
        Dlist *temp_result_head = NULL, *temp_result_tail = NULL;
        int carry = 0;

        /* Multiply current digit of num2 with all digits of num1 */
        while (num1 != NULL || carry != 0)
        {
            int digit1 = (num1 != NULL) ? num1->data : 0;
            int product = digit1 * digit2 + carry;

            carry = product / 10;
            product = product % 10;

            /* Create node for temporary result */
            Dlist *new_node = (Dlist *)malloc(sizeof(Dlist));
            if (new_node == NULL) return FAILURE;
            new_node->data = product;
            new_node->prev = NULL;
            new_node->next = NULL;

            if (temp_result_head == NULL)
            {
                temp_result_head = temp_result_tail = new_node;
            }
            else
            {
                new_node->next = temp_result_head;
                temp_result_head->prev = new_node;
                temp_result_head = new_node;
            }

            if (num1 != NULL) num1 = num1->prev;
        }

        /* Add zeros at the end based on position */
        for (int i = 0; i < position; i++)
        {
            Dlist *zero_digit = (Dlist *)malloc(sizeof(Dlist));
            if (zero_digit == NULL) return FAILURE;
            zero_digit->data = 0;
            zero_digit->prev = NULL;
            zero_digit->next = NULL;

            temp_result_tail->next = zero_digit;
            zero_digit->prev = temp_result_tail;
            temp_result_tail = zero_digit;
        }

        /* Add temporary result to main result */
        Dlist *temp_headR = *headR, *temp_tailR = *tailR;
        *headR = *tailR = NULL;
        addition(&temp_headR, &temp_tailR, &temp_result_head, &temp_result_tail, headR, tailR);

        /* Clean up temporary lists */
        delete_list(&temp_headR, &temp_tailR);
        delete_list(&temp_result_head, &temp_result_tail);

        position++;
        num2 = num2->prev;
    }

    /* Apply sign */
    if (sign == -1 && *headR != NULL)
    {
        (*headR)->data = -(*headR)->data;
    }

    return SUCCESS;
}
