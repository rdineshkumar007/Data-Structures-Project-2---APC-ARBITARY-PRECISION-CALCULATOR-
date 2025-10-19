/*
Name  : Dineshkumar R
Date  : 15/10/2025
Title : APC - Arbitary Precision Calculator

*/#include "apc.h"

/* Subtraction of two large numbers */
int subtraction(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR)
{
    /* Handle negative numbers */
    if ((*head1)->data < 0 && (*head2)->data < 0)
    {
        /* Both negative: (-a) - (-b) = b - a */
        (*head1)->data = -(*head1)->data;
        (*head2)->data = -(*head2)->data;
        return subtraction(head2, tail2, head1, tail1, headR, tailR);
    }
    else if ((*head1)->data < 0)
    {
        /* First negative, second positive: (-a) - b = -(a + b) */
        (*head1)->data = -(*head1)->data;
        addition(head1, tail1, head2, tail2, headR, tailR);
        if (*headR != NULL)
            (*headR)->data = -(*headR)->data;
        return SUCCESS;
    }
    else if ((*head2)->data < 0)
    {
        /* First positive, second negative: a - (-b) = a + b */
        (*head2)->data = -(*head2)->data;
        return addition(head1, tail1, head2, tail2, headR, tailR);
    }

    /* Both positive: determine which is larger */
    int result_sign = 1;
    if (compare_lists(*head1, *head2) < 0)
    {
        /* Swap if first number is smaller */
        Dlist *temp_head = *head1, *temp_tail = *tail1;
        *head1 = *head2;
        *tail1 = *tail2;
        *head2 = temp_head;
        *tail2 = temp_tail;
        result_sign = -1;
    }

    /* Perform subtraction */
    int borrow = 0;
    Dlist *num1 = *tail1, *num2 = *tail2;

    while (num1 != NULL || num2 != NULL)
    {
        int digit1 = (num1 != NULL) ? num1->data : 0;
        int digit2 = (num2 != NULL) ? num2->data : 0;

        int diff = digit1 - digit2 - borrow;

        if (diff < 0)
        {
            diff += 10;
            borrow = 1;
        }
        else
        {
            borrow = 0;
        }

        /* Create new node */
        Dlist *new_node = (Dlist *)malloc(sizeof(Dlist));
        if (new_node == NULL)
            return FAILURE;

        new_node->data = diff;
        new_node->next = NULL;
        new_node->prev = NULL;

        /* Insert at beginning */
        if (*headR == NULL)
        {
            *headR = *tailR = new_node;
        }
        else
        {
            new_node->next = *headR;
            (*headR)->prev = new_node;
            *headR = new_node;
        }

        if (num1 != NULL) num1 = num1->prev;
        if (num2 != NULL) num2 = num2->prev;
    }

    /* Apply sign if needed */
    if (result_sign == -1 && *headR != NULL)
    {
        (*headR)->data = -(*headR)->data;
    }

    /* Remove leading zeros */
    while (*headR != NULL && (*headR)->data == 0 && (*headR)->next != NULL)
    {
        Dlist *temp = *headR;
        *headR = (*headR)->next;
        (*headR)->prev = NULL;
        free(temp);
    }

    return SUCCESS;
}
