#ifndef COMMON_H
#define COMMON_H

#include "types.h"

int number_validate(const char *str);

int my_atoi(const char *str, int*result);

int insert_first(Dlist **head, Dlist **tail, int data);

int insert_last(Dlist **head, Dlist **tail, int data);
int compare_lists(Dlist *head1, Dlist *head2);

void list_print(Dlist *head);

#endif