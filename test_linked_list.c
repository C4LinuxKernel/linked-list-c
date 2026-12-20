#include <assert.h>
#include <stdio.h>
#include <stdbool.h>

#include "linked_list.h"

/* =========================================================
 * Test helpers
 * ========================================================= */

 static void assert_list (Node *head, const int *expected, size_t n) {
    Node *current = head;

    for (size_t i = 0; i < n; i++) {
        assert (current != NULL);
        assert (current -> value == expected [i]);

        current = current -> next;
    }
    assert (current == NULL);
 }

 static Node *make_list (const int *values, size_t n) {
    
    Node *head = NULL;

    for (size_t i = 0; i < n; i++) {
        head = insert_at_tail (head, values [i]);
    }

    return head;
 }

 
/* =========================================================
 * insert_at_head
 * ========================================================= */


static void test_insert_at_head_empty(void)
{
    Node *head = NULL;

    head = insert_at_head(head, 10);

    int expected[] = {10};

    assert_list(head, expected, 1);

    free_list(head);

    printf("PASS: insert_at_head_empty\n");
}

static void test_insert_at_head(void)
{
    Node *head = NULL;

    head = insert_at_head(head, 10);
    head = insert_at_head(head, 20);
    head = insert_at_head(head, 30);

    int expected[] = {30, 20, 10};

    assert_list(head, expected, 3);

    free_list(head);

    printf("PASS: insert_at_head\n");
}

/* =========================================================
 * insert_at_tail
 * ========================================================= */

static void test_insert_at_tail_empty(void)
{
    Node *head = NULL;

    head = insert_at_tail(head, 10);

    int expected[] = {10};

    assert_list(head, expected, 1);

    free_list(head);

    printf("PASS: insert_at_tail_empty\n");
}

static void test_insert_at_tail(void)
{
    Node *head = NULL;

    head = insert_at_tail(head, 10);
    head = insert_at_tail(head, 20);
    head = insert_at_tail(head, 30);

    int expected[] = {10, 20, 30};

    assert_list(head, expected, 3);

    free_list(head);

    printf("PASS: insert_at_tail\n");
}

/* =========================================================
 * insert_after
 * ========================================================= */

static void test_insert_after_match(void)
{
    int values[] = {10, 20, 30};
    Node *head = make_list(values, 3);

    head = insert_after(head, 25, 20);

    int expected[] = {10, 20, 25, 30};
    assert_list(head, expected, 4);

    free_list(head);

    printf("PASS: insert_after_match\n");
}

static void test_insert_after_empty(void)
{
    Node *head = insert_after(NULL, 10, 5);

    int expected[] = {10};
    assert_list(head, expected, 1);

    free_list(head);

    printf("PASS: insert_after_empty\n");
}

static void test_insert_after_target_missing_appends(void)
{
    int values[] = {10, 20};
    Node *head = make_list(values, 2);

    head = insert_after(head, 30, 99);

    int expected[] = {10, 20, 30};
    assert_list(head, expected, 3);

    free_list(head);

    printf("PASS: insert_after_target_missing_appends\n");
}

/* =========================================================
 * delete_at_head
 * ========================================================= */

static void test_delete_head_empty(void)
{
    Node *head = NULL;

    head = delete_at_head(head);

    assert(head == NULL);

    printf("PASS: delete_head_empty\n");
}

static void test_delete_head(void)
{
    int values[] = {10, 20, 30};

    Node *head = make_list(values, 3);

    head = delete_at_head(head);

    int expected[] = {20, 30};

    assert_list(head, expected, 2);

    free_list(head);

    printf("PASS: delete_head\n");
}

static void test_delete_head_single(void)
{
    int values[] = {10};

    Node *head = make_list(values, 1);

    head = delete_at_head(head);

    assert(head == NULL);

    printf("PASS: delete_head_single\n");
}

/* =========================================================
 * delete_at_tail
 * ========================================================= */

static void test_delete_tail_empty(void)
{
    Node *head = NULL;

    head = delete_at_tail(head);

    assert(head == NULL);

    printf("PASS: delete_tail_empty\n");
}

static void test_delete_tail_single(void)
{
    int values[] = {10};

    Node *head = make_list(values, 1);

    head = delete_at_tail(head);

    assert(head == NULL);

    printf("PASS: delete_tail_single\n");
}

static void test_delete_tail(void)
{
    int values[] = {10, 20, 30};

    Node *head = make_list(values, 3);

    head = delete_at_tail(head);

    int expected[] = {10, 20};

    assert_list(head, expected, 2);

    free_list(head);

    printf("PASS: delete_tail\n");
}

/* =========================================================
 * delete_first_match
 * ========================================================= */

static void test_delete_first_match(void)
{
    int values[] = {10, 20, 20, 30};

    Node *head = make_list(values, 4);

    head = delete_first_match(head, 20);

    int expected[] = {10, 20, 30};

    assert_list(head, expected, 3);

    free_list(head);

    printf("PASS: delete_first_match\n");
}

static void test_delete_first_match_not_found(void)
{
    int values[] = {10, 20, 30};

    Node *head = make_list(values, 3);

    head = delete_first_match(head, 99);

    int expected[] = {10, 20, 30};

    assert_list(head, expected, 3);

    free_list(head);

    printf("PASS: delete_first_match_not_found\n");
}

static void test_delete_first_match_head(void)
{
    int values[] = {10, 20, 30};

    Node *head = make_list(values, 3);

    head = delete_first_match(head, 10);

    int expected[] = {20, 30};

    assert_list(head, expected, 2);

    free_list(head);

    printf("PASS: delete_first_match_head\n");
}

/* =========================================================
 * delete_all_matches
 * ========================================================= */

static void test_delete_all_matches(void)
{
    int values[] = {10, 20, 20, 30, 20};

    Node *head = make_list(values, 5);

    int num_deleted = 0;

    head = delete_all_matches(head, 20, &num_deleted);

    assert(num_deleted == 3);

    int expected[] = {10, 30};

    assert_list(head, expected, 2);

    free_list(head);

    printf("PASS: delete_all_matches\n");
}

static void test_delete_all_matches_not_found(void)
{
    int values[] = {10, 20, 30};

    Node *head = make_list(values, 3);

    int num_deleted = 0;

    head = delete_all_matches(head, 99, &num_deleted);

    assert(num_deleted == 0);

    int expected[] = {10, 20, 30};

    assert_list(head, expected, 3);

    free_list(head);

    printf("PASS: delete_all_matches_not_found\n");
}

static void test_delete_all_matches_everything(void)
{
    int values[] = {20, 20, 20};

    Node *head = make_list(values, 3);

    int num_deleted = 0;

    head = delete_all_matches(head, 20, &num_deleted);

    assert(num_deleted == 3);
    assert(head == NULL);

    printf("PASS: delete_all_matches_everything\n");
}

static void test_delete_all_match_legacy_name(void)
{
    int values[] = {10, 20, 20};
    Node *head = make_list(values, 3);
    int num_deleted = 0;

    head = delete_all_match(head, 20, &num_deleted);

    assert(num_deleted == 2);
    int expected[] = {10};
    assert_list(head, expected, 1);
    free_list(head);

    printf("PASS: delete_all_match_legacy_name\n");
}

/* =========================================================
 * efficient_delete_match
 * ========================================================= */

static void test_efficient_delete_match(void)
{
    int values[] = {20, 20, 10, 20, 30, 20};

    Node *head = make_list(values, 6);

    int num_deleted = 0;

    head = efficient_delete_match(head, 20, &num_deleted);

    assert(num_deleted == 4);

    int expected[] = {10, 30};

    assert_list(head, expected, 2);

    free_list(head);

    printf("PASS: efficient_delete_match\n");
}

static void test_efficient_delete_match_all(void)
{
    int values[] = {20, 20, 20};

    Node *head = make_list(values, 3);

    int num_deleted = 0;

    head = efficient_delete_match(head, 20, &num_deleted);

    assert(num_deleted == 3);
    assert(head == NULL);

    printf("PASS: efficient_delete_match_all\n");
}

static void test_efficient_delete_match_empty(void)
{
    int num_deleted = -1;
    Node *head = efficient_delete_match(NULL, 20, &num_deleted);

    assert(head == NULL);
    assert(num_deleted == 0);

    printf("PASS: efficient_delete_match_empty\n");
}

static void test_efficient_delete_match_single(void)
{
    int values[] = {20};
    Node *head = make_list(values, 1);
    int num_deleted = 0;

    head = efficient_delete_match(head, 20, &num_deleted);

    assert(num_deleted == 1);
    assert(head == NULL);

    printf("PASS: efficient_delete_match_single\n");
}

static void test_efficient_delete_match_not_found(void)
{
    int values[] = {20};
    Node *head = make_list(values, 1);
    int num_deleted = 0;

    head = efficient_delete_match(head, 99, &num_deleted);

    assert(num_deleted == 0);
    int expected[] = {20};
    assert_list(head, expected, 1);

    free_list(head);

    printf("PASS: efficient_delete_match_not_found\n");
}

/* =========================================================
 * free_list
 * ========================================================= */

static void test_free_list_empty(void)
{
    free_list(NULL);

    printf("PASS: free_list_empty\n");
}

static void test_free_list(void)
{
    int values[] = {10, 20, 30};
    Node *head = make_list(values, 3);

    free_list(head);

    printf("PASS: free_list\n");
}

static void test_delete_list(void)
{
    int values[] = {10, 20, 30};
    Node *head = make_list(values, 3);

    head = delete_list(head);

    assert(head == NULL);

    printf("PASS: delete_list\n");
}

static void test_append_list(void)
{
    int first_values[] = {10, 20};
    int second_values[] = {30, 40};
    Node *first = make_list(first_values, 2);
    Node *second = make_list(second_values, 2);

    first = append_list(first, second);

    int expected[] = {10, 20, 30, 40};
    assert_list(first, expected, 4);
    free_list(first);

    printf("PASS: append_list\n");
}

static void test_replace_matches(void)
{
    int values[] = {10, 20, 10};
    Node *head = make_list(values, 3);

    replace_matches(head, 10, 99);

    int expected[] = {99, 20, 99};
    assert_list(head, expected, 3);
    free_list(head);

    printf("PASS: replace_matches\n");
}

/* =========================================================
 * sort_list
 * ========================================================= */

static void test_sort_list(void)
{
    int values[] = {5, 1, 4, 2, 3};
    Node *head = make_list(values, 5);

    sort_list(head);

    int expected[] = {1, 2, 3, 4, 5};
    assert_list(head, expected, 5);

    free_list(head);

    int single_value[] = {42};
    head = make_list(single_value, 1);
    sort_list(head);
    assert_list(head, single_value, 1);
    free_list(head);

    sort_list(NULL);

    printf("PASS: sort_list\n");
}

/* =========================================================
 * delete_duplicates
 * ========================================================= */

static void test_delete_duplicates(void)
{
    int values[] = {3, 1, 3, 2, 1, 4};
    Node *head = make_list(values, 6);

    delete_duplicates(head);

    int expected[] = {3, 1, 2, 4};
    assert_list(head, expected, 4);

    free_list(head);

    int single_value[] = {42};
    head = make_list(single_value, 1);
    delete_duplicates(head);
    assert_list(head, single_value, 1);
    free_list(head);

    delete_duplicates(NULL);

    printf("PASS: delete_duplicates\n");
}

/* =========================================================
 * reverse
 * ========================================================= */

static void test_reverse(void)
{
    int values[] = {10, 20, 30};

    Node *head = make_list(values, 3);

    head = reverse_list(head);

    int expected[] = {30, 20, 10};

    assert_list(head, expected, 3);

    free_list(head);

    printf("PASS: reverse\n");
}

static void test_reverse_empty(void)
{
    Node *head = NULL;

    head = reverse_list(head);

    assert(head == NULL);

    printf("PASS: reverse_empty\n");
}

/* =========================================================
 * length
 * ========================================================= */

static void test_length(void)
{
    int values[] = {10, 20, 30};

    Node *head = make_list(values, 3);

    assert(list_length(head) == 3);
    assert(length(head) == 3);
    assert(recursive_length(head) == 3);

    free_list(head);

    printf("PASS: length\n");
}

static void test_count_matches(void)
{
    int values[] = {10, 20, 20, 30};
    Node *head = make_list(values, 4);

    assert(count_matches(head, 20) == 2);
    assert(count_matches(head, 99) == 0);

    free_list(head);

    printf("PASS: count_matches\n");
}

/* =========================================================
 * contains
 * ========================================================= */

static void test_contains(void)
{
    int values[] = {10, 20, 30};

    Node *head = make_list(values, 3);

    assert(is_list_contains(head, 20) == true);
    assert(is_list_contains(head, 99) == false);
    assert(is_member(head, 20) == true);
    assert(is_member(head, 99) == false);

    free_list(head);

    printf("PASS: contains\n");
}

/* =========================================================
 * Main
 * ========================================================= */

int main(void)
{
    test_insert_at_head_empty();
    test_insert_at_head();

    test_insert_at_tail_empty();
    test_insert_at_tail();

    test_insert_after_match();
    test_insert_after_empty();
    test_insert_after_target_missing_appends();

    test_delete_head_empty();
    test_delete_head();
    test_delete_head_single();

    test_delete_tail_empty();
    test_delete_tail_single();
    test_delete_tail();

    test_delete_first_match();
    test_delete_first_match_not_found();
    test_delete_first_match_head();

    test_delete_all_matches();
    test_delete_all_matches_not_found();
    test_delete_all_matches_everything();
    test_delete_all_match_legacy_name();

    test_efficient_delete_match();
    test_efficient_delete_match_all();
    test_efficient_delete_match_empty();
    test_efficient_delete_match_single();
    test_efficient_delete_match_not_found();

    test_free_list_empty();
    test_free_list();
    test_delete_list();
    test_append_list();
    test_replace_matches();

    test_sort_list();
    test_delete_duplicates();

    test_reverse();
    test_reverse_empty();

    test_length();
    test_count_matches();
    test_contains();

    printf("\nALL TESTS PASSED\n");

    return 0;
}