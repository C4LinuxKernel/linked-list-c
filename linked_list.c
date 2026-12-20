/*
 * Consolidated library implementation from the 2_3-2_11 demos.
 * Evolution: traversal/printing; head/tail insertion and deletion; length,
 * membership, counting, and replacement; first/all/efficient match deletion;
 * reverse and append; sorting and duplicate removal; insert-after and cleanup.
 * Demo main() functions and their commented-out test snippets remain in the
 * original demo files; this file contains reusable list operations only.
 */

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "linked_list.h"

void print_list (Node *head)
{
    size_t index = 0;
    for (Node *current = head; current != NULL; current = current->next) {
        printf("Node %zu: %d\n", index++, current->value);
    }
}

Node *insert_at_head (Node *head, int value)
{
    Node *new_node = calloc(1, sizeof *new_node);
    if (new_node == NULL) {
        return head;
    }

    new_node->value = value;
    new_node->next = head;
    return new_node;
}

Node *insert_at_tail (Node *head, int value)
{
    Node *new_node = calloc(1, sizeof *new_node);
    if (new_node == NULL) {
        return head;
    }

    new_node->value = value;
    if (head == NULL) {
        return new_node;
    }

    Node *current = head;
    while (current->next != NULL) {
        current = current->next;
    }
    current->next = new_node;
    return head;
}

Node *insert_after (Node *head, int new_value, int after_value)
{
    Node *new_node = calloc(1, sizeof *new_node);
    if (new_node == NULL) {
        return head;
    }

    new_node->value = new_value;
    if (head == NULL) {
        return new_node;
    }

    Node *current = head;
    while (current->next != NULL && current->value != after_value) {
        current = current->next;
    }

    new_node->next = current->next;
    current->next = new_node;
    return head;
}

Node *delete_at_head (Node *head)
{
    if (head == NULL) {
        return NULL;
    }

    Node *new_head = head->next;
    free(head);
    return new_head;
}

Node *delete_first_match (Node *head, int value)
{
    Node **link = &head;

    while (*link != NULL) {
        if ((*link)->value == value) {
            Node *removed = *link;
            *link = removed->next;
            free(removed);
            break;
        }
        link = &(*link)->next;
    }

    return head;
}

Node *efficient_delete_match (Node *head, int value, int *num_deleted)
{
    *num_deleted = 0;
    Node **link = &head;

    while (*link != NULL) {
        if ((*link)->value == value) {
            Node *removed = *link;
            *link = removed->next;
            free(removed);
            ++*num_deleted;
        } else {
            link = &(*link)->next;
        }
    }

    return head;
}

Node *delete_all_matches (Node *head, int value, int *num_deleted)
{
    return efficient_delete_match(head, value, num_deleted);
}

Node *delete_all_match (Node *head, int value, int *num_deleted)
{
    return delete_all_matches(head, value, num_deleted);
}

void replace_matches (Node *node, int find_value, int replace_value)
{
    while (node != NULL) {
        if (node->value == find_value) {
            node->value = replace_value;
        }
        node = node->next;
    }
}

Node *append_list (Node *head1, Node *head2)
{
    if (head1 == NULL) {
        return head2;
    }

    Node *tail = head1;
    while (tail->next != NULL) {
        tail = tail->next;
    }
    tail->next = head2;
    return head1;
}

Node *reverse_list (Node *head)
{
    Node *previous = NULL;
    Node *current = head;

    while (current != NULL) {
        Node *next = current->next;
        current->next = previous;
        previous = current;
        current = next;
    }

    return previous;
}

size_t list_length (Node *head)
{
    size_t count = 0;
    for (Node *current = head; current != NULL; current = current->next) {
        ++count;
    }
    return count;
}

int length (Node *head)
{
    int count = 0;
    for (Node *current = head; current != NULL; current = current->next) {
        ++count;
    }
    return count;
}

int recursive_length (Node *node)
{
    if (node == NULL) {
        return 0;
    }
    return 1 + recursive_length(node->next);
}

int count_matches (Node *node, int value)
{
    int count = 0;
    for (Node *current = node; current != NULL; current = current->next) {
        if (current->value == value) {
            ++count;
        }
    }
    return count;
}

bool is_list_contains (Node *head, int value)
{
    for (Node *current = head; current != NULL; current = current->next) {
        if (current->value == value) {
            return true;
        }
    }
    return false;
}

bool is_member (Node *node, int value)
{
    return is_list_contains(node, value);
}

Node *delete_at_tail (Node *head)
{
    if (head == NULL) {
        return NULL;
    }

    if (head->next == NULL) {
        free(head);
        return NULL;
    }

    Node *previous = head;
    Node *current = head->next;

    while (current->next != NULL) {
        previous = current;
        current = current->next;
    }

    previous->next = NULL;
    free(current);
    return head;
}

void sort_list (Node *head)
{
    bool swapped;

    if (head == NULL) {
        return;
    }

    do {
        swapped = false;
        Node *current = head;

        while (current->next != NULL) {
            if (current->value > current->next->value) {
                int value = current->value;
                current->value = current->next->value;
                current->next->value = value;
                swapped = true;
            }
            current = current->next;
        }
    } while (swapped);
}

void delete_duplicates (Node *head)
{
    Node *current = head;

    while (current != NULL) {
        Node *previous = current;
        Node *candidate = current->next;

        while (candidate != NULL) {
            if (candidate->value == current->value) {
                previous->next = candidate->next;
                free(candidate);
                candidate = previous->next;
            } else {
                previous = candidate;
                candidate = candidate->next;
            }
        }
        current = current->next;
    }
}

void free_list (Node *head)
{
    while (head != NULL) {
        Node *next = head->next;
        free(head);
        head = next;
    }
}

Node *delete_list (Node *head)
{
    free_list(head);
    return NULL;
}
