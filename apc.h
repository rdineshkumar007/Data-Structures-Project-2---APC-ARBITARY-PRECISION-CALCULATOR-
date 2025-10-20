/*
Name  : Dineshkumar R
Date  : 15/10/2025
Title : APC - Arbitary Precision Calculator
*/
#ifndef APC_H
#define APC_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define SUCCESS 0
#define FAILURE -1

typedef struct node
{
    struct node *prev;
    int data;
    struct node *next;
} Dlist;

/* Function prototypes */
void digit_to_list(Dlist **head, Dlist **tail, char *num_str);
int addition(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR);
int subtraction(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR);
int multiplication(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR);
int division(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR);
void print_list(Dlist *head);
void delete_list(Dlist **head, Dlist **tail);
int compare_lists(Dlist *head1, Dlist *head2);
int is_zero(Dlist *head);
int insert_at_last(Dlist **head, Dlist **tail, int data);

#endif
