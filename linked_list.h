#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include <stddef.h>
#include <stdbool.h>

typedef struct node {
    int value;
    struct node *next;
} Node;

/* On allocation failure, insertion leaves the list unchanged and returns head. */
Node *insert_at_head (Node *head, int value);
Node *insert_at_tail (Node *head, int value);
/* Inserts after the first matching value; appends if no match is found. */
Node *insert_after (Node *head, int new_value, int after_value);

void print_list (Node *head);

Node *delete_at_head (Node *head);
Node *delete_at_tail (Node *head);
Node *delete_first_match (Node *head, int value);
Node *delete_all_matches (Node *head, int value, int *num_deleted);
/* Legacy singular-name wrapper for delete_all_matches. */
Node *delete_all_match (Node *head, int value, int *num_deleted);
Node *efficient_delete_match (Node *head, int value, int *num_deleted);

Node *append_list (Node *head1, Node *head2);
Node *delete_list (Node *head);

void replace_matches (Node *node, int find_value, int replace_value);
void sort_list (Node *head);
void delete_duplicates (Node *head);

Node *reverse_list (Node *head);

size_t list_length (Node *head);
int length (Node *head);
int recursive_length (Node *node);
int count_matches (Node *node, int value);
bool is_list_contains (Node *head, int value);
bool is_member (Node *node, int value);

void free_list (Node *head);

#endif // LINKED_LIST_H