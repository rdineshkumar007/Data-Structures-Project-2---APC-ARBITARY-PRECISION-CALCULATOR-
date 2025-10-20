/*
Name  : Dineshkumar R
Date  : 15/10/2025
Title : APC - Arbitary Precision Calculator
*/
#include "apc.h"

/* Convert string of digits to doubly linked list */
void digit_to_list(Dlist **head, Dlist **tail, char *num_str)
{
    int start_index = 0;

    /* Handle negative numbers */
    if (num_str[0] == '-')
    {
        start_index = 1;
    }

    /* Convert each character to digit and create node */
    for (int i = start_index; num_str[i] != '\0'; i++)
    {
        if (!isdigit(num_str[i]))
            continue;

        /* Create new node */
        Dlist *new_node = (Dlist *)malloc(sizeof(Dlist));
        if (new_node == NULL)
        {
            printf("Memory allocation failed\n");
            return;
        }

        new_node->data = num_str[i] - '0';  // Convert char to int
        new_node->prev = NULL;
        new_node->next = NULL;

        /* Add to linked list */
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
    }

    /* Store negative sign in first node if needed */
    if (start_index == 1 && *head != NULL)
    {
        (*head)->data = -(*head)->data;  // Make first digit negative to indicate negative number
    }
}

/* Print the linked list as a number */
void print_list(Dlist *head)
{
    if (head == NULL)
    {
        printf("0\n");
        return;
    }

    /* Handle negative numbers WITHOUT modifying data */
    if (head->data < 0 && head->data != -1) /* -1 is decimal point */
    {
        printf("-");
        printf("%d", -(head->data));  /* Print absolute value without changing stored data */

        /* Print remaining digits */
        Dlist *temp = head->next;
        while (temp != NULL)
        {
            if (temp->data == -1)
                printf(".");
            else
                printf("%d", temp->data);
            temp = temp->next;
        }
    }
    else
    {
        /* Print all digits handling decimal points */
        Dlist *temp = head;
        while (temp != NULL)
        {
            if (temp->data == -1)
                printf(".");
            else
                printf("%d", temp->data);
            temp = temp->next;
        }
    }
    printf("\n");
}

/* Free memory allocated for linked list */
void delete_list(Dlist **head, Dlist **tail)
{
    if (*head == NULL)
        return;

    Dlist *temp = *head;
    while (temp != NULL)
    {
        Dlist *to_delete = temp;
        temp = temp->next;
        free(to_delete);
    }

    *head = *tail = NULL;
}

/* Compare two numbers represented as linked lists */
int compare_lists(Dlist *head1, Dlist *head2)
{
    /* Handle negative numbers */
    int sign1 = (head1->data < 0) ? -1 : 1;
    int sign2 = (head2->data < 0) ? -1 : 1;

    if (sign1 != sign2)
        return (sign1 > sign2) ? 1 : -1;

    /* Count digits */
    int len1 = 0, len2 = 0;
    Dlist *temp1 = head1, *temp2 = head2;

    while (temp1 != NULL) { len1++; temp1 = temp1->next; }
    while (temp2 != NULL) { len2++; temp2 = temp2->next; }

    if (len1 != len2)
        return (len1 > len2) ? 1 : -1;

    /* Compare digit by digit */
    temp1 = head1;
    temp2 = head2;
    while (temp1 != NULL && temp2 != NULL)
    {
        int digit1 = abs(temp1->data);
        int digit2 = abs(temp2->data);

        if (digit1 != digit2)
            return (digit1 > digit2) ? 1 : -1;

        temp1 = temp1->next;
        temp2 = temp2->next;
    }

    return 0;  // Equal
}

/* Check if number is zero */
int is_zero(Dlist *head)
{
    Dlist *temp = head;
    while (temp != NULL)
    {
        if (temp->data != 0)
            return 0;
        temp = temp->next;
    }
    return 1;
}

/* Addition of two large numbers */
int addition(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR)
{
    /* Handle negative numbers - for simplicity, convert subtraction */
    if ((*head1)->data < 0 && (*head2)->data < 0)
    {
        /* Both negative: result is negative of their sum */
        (*head1)->data = -(*head1)->data;
        (*head2)->data = -(*head2)->data;
        addition(head1, tail1, head2, tail2, headR, tailR);
        if (*headR != NULL)
            (*headR)->data = -(*headR)->data;
        return SUCCESS;
    }
    else if ((*head1)->data < 0)
    {
        /* First negative, second positive: perform subtraction */
        (*head1)->data = -(*head1)->data;
        return subtraction(head2, tail2, head1, tail1, headR, tailR);
    }
    else if ((*head2)->data < 0)
    {
        /* First positive, second negative: perform subtraction */
        (*head2)->data = -(*head2)->data;
        return subtraction(head1, tail1, head2, tail2, headR, tailR);
    }

    /* Both positive: perform addition */
    int carry = 0;
    Dlist *num1 = *tail1, *num2 = *tail2;

    while (num1 != NULL || num2 != NULL || carry != 0)
    {
        int sum = carry;

        if (num1 != NULL)
        {
            sum += num1->data;
            num1 = num1->prev;
        }

        if (num2 != NULL)
        {
            sum += num2->data;
            num2 = num2->prev;
        }

        carry = sum / 10;
        sum = sum % 10;

        /* Create new node for result */
        Dlist *new_node = (Dlist *)malloc(sizeof(Dlist));
        if (new_node == NULL)
            return FAILURE;

        new_node->data = sum;
        new_node->next = NULL;
        new_node->prev = NULL;

        /* Insert at beginning of result list */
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
    }

    return SUCCESS;
}
