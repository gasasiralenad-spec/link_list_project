/*
 * ============================================================================
 *  Assignment: C List (your own linked list library)
 *  Course:     C Programming
 *
 *  Name:       [GASASIRALeonard]
 *  Student ID: [20251SEN148]
 * ============================================================================
 *
 *  HOW TO BUILD AND RUN
 *      make
 *      ./c_list
 *
 *  `make` compiles this file together with main.c (your test program) using
 *  -Wall -Wextra -Werror. If it builds for you, it builds for the grader.
 *
 *  QUICK RULES (see the README for details)
 *   - Read c_list.h first: its comments are the specification. Don't edit it.
 *   - The only library functions allowed in this file are malloc and free.
 *     No printf here: print from main.c instead.
 *   - Don't change any function's name, return type, or parameters.
 *   - Every node you remove must be freed exactly once. Never use a node
 *     after freeing it: save what you need from it BEFORE calling free.
 *   - list->size must always equal the number of nodes.
 *   - On failure (return -1), change nothing: not the list, not *out.
 *
 *  ABOUT THE "YOUR NOTES" BOXES
 *   Each function has a box for your approach, the edge cases you handled,
 *   and how you tested them. The notes are not graded, but writing them is the
 *   best way to check you understand your own code.
 *
 *  DRAW FIRST. For every function, draw the nodes as boxes and the next
 *  pointers as arrows. Work out which arrows change, and in what order,
 *  before writing any code.
 * ============================================================================
 */

#include <stdlib.h>   /* malloc, free, NULL */
#include "c_list.h"


/* ============================================================================
 *  HELPER FUNCTIONS (optional, write your own here)
 * ============================================================================ */

static Node *make_node(int val, Node *next_node)
{
    Node *created = malloc(sizeof(Node));
    if (created == NULL) {
        return NULL;
    }
    created->value = val;
    created->next = next_node;
    return created;
}

static Node *step_to_node(const List *list, size_t pos)
{
    Node *walker = list->head;
    for (size_t i = 0; i < pos; i++) {
        walker = walker->next;
    }
    return walker;
}


/* ============================================================================
 *  LEVEL 1: creating, adding, destroying
 * ============================================================================ */

/*
 *  list_create: allocate a new, empty List (head NULL, size 0) and return it.
 *  Return NULL if malloc fails.
 *
 *  YOUR NOTES
 *   Approach:
 *    Allocate a List struct on the heap with malloc, initialize head to NULL
 *    and size to 0, and return the pointer (or NULL if allocation fails).
 *
 *   Edge cases I handled:
 *    Checked for a failed malloc call so NULL is safely returned instead of
 *    dereferencing a null pointer, and explicitly set both fields since heap
 *    memory is uninitialized.
 *
 *   How I tested it:
 *    Ran the create_basic and destroy_created test cases via run_tests.py
 *    and verified in main.c that a newly created list starts empty with
 *    size 0 and zero memory leaks.
 */
List *list_create(void)
{
    List *fresh_list = malloc(sizeof(List));
    if (fresh_list == NULL) {
        return NULL;
    }
    fresh_list->head = NULL;
    fresh_list->size = 0;
    return fresh_list;
}


/*
 *  list_destroy: free every node, then the List itself.
 *
 *  YOUR NOTES
 *   Approach:
 *    Walk from list->head using a current pointer, save current->next in a
 *    temporary pointer before calling free(current), move to the saved next
 *    node, and free the List struct itself at the end.
 *
 *   Edge cases I handled:
 *    Empty lists (head is NULL), lists created by list_create, single-node
 *    lists, and longer lists (3 nodes and 20 nodes) without reading freed
 *    memory or leaking allocations.
 *
 *   How I tested it:
 *    Tested destroy_empty, destroy_one, destroy_three, destroy_long, and
 *    destroy_created with the test runner and checked that memory tracking
 *    reported every allocation freed once.
 */
void list_destroy(List *list)
{
    Node *current = list->head;
    while (current != NULL) {
        Node *upcoming = current->next;
        free(current);
        current = upcoming;
    }
    free(list);
}


/*
 *  list_push_front: add a new node holding `value` at the FRONT.
 *  Return 0, or -1 if malloc fails.
 *
 *  YOUR NOTES
 *   Approach:
 *    Create a new node whose next pointer points to the old list->head,
 *    update list->head to point to the new node, increment list->size, and
 *    return 0.
 *
 *   Edge cases I handled:
 *    Pushing onto an empty list (new node's next becomes NULL and becomes
 *    head), pushing multiple items in sequence, negative and zero values,
 *    longer lists, and returning -1 without changing state if malloc fails.
 *
 *   How I tested it:
 *    Ran push_front_basic, push_front_empty, push_front_many,
 *    push_front_values, and push_front_long through run_tests.py and checked
 *    front insertion in main.c.
 */
int list_push_front(List *list, int value)
{
    Node *added = make_node(value, list->head);
    if (added == NULL) {
        return -1;
    }
    list->head = added;
    list->size++;
    return 0;
}


/*
 *  list_push_back: add a new node holding `value` at the END.
 *  Return 0, or -1 if malloc fails.
 *
 *  YOUR NOTES
 *   Approach:
 *    Allocate a new node with next set to NULL. If the list is empty, set
 *    list->head to this node; otherwise walk to the last node (where next is
 *    NULL) and attach the new node there, then increment list->size.
 *
 *   Edge cases I handled:
 *    Empty list where the new node becomes the head, single-node list,
 *    repeated pushes, negative/zero values, 20-node list, and failed malloc
 *    returning -1 without modifying the list.
 *
 *   How I tested it:
 *    Executed push_back_basic, push_back_empty, push_back_one,
 *    push_back_many, push_back_values, and push_back_long using the Python
 *    test script and verified output order in main.c.
 */
int list_push_back(List *list, int value)
{
    Node *added = make_node(value, NULL);
    if (added == NULL) {
        return -1;
    }

    if (list->head == NULL) {
        list->head = added;
    } else {
        Node *last = step_to_node(list, list->size - 1);
        last->next = added;
    }

    list->size++;
    return 0;
}


/* ============================================================================
 *  LEVEL 2: reading and removing the front
 * ============================================================================ */

/*
 *  list_get: store the value at position `index` in *out and return 0.
 *  Return -1 if index >= size (list and *out unchanged).
 *
 *  YOUR NOTES
 *   Approach:
 *    Validate that index is strictly less than list->size first. Step
 *    forward index times from list->head, write that node's value to *out,
 *    and return 0.
 *
 *   Edge cases I handled:
 *    Empty list, index equal to list->size (out of bounds), index far past
 *    the end, first/middle/last indexes, and negative stored values while
 *    leaving *out untouched on failure.
 *
 *   How I tested it:
 *    Ran all list_get tests in visible_tests.json (including get_at_size,
 *    get_empty, get_every, and get_negative_value) and tested valid/invalid
 *    reads in main.c.
 */
int list_get(const List *list, size_t index, int *out)
{
    if (index >= list->size) {
        return -1;
    }

    Node *target = step_to_node(list, index);
    *out = target->value;
    return 0;
}


/*
 *  list_pop_front: remove the FIRST node, store its value in *out, free it,
 *  and return 0. Return -1 if the list is empty (*out unchanged).
 *
 *  YOUR NOTES
 *   Approach:
 *    If the list is empty, return -1 immediately. Otherwise save the head
 *    node, copy its value into *out, move list->head to old_head->next, free
 *    old_head, decrement list->size, and return 0.
 *
 *   Edge cases I handled:
 *    Empty list (returns -1 and leaves *out unchanged), single-node list
 *    (list becomes empty with head = NULL and size = 0), popping all nodes
 *    until empty and popping once more, and negative values.
 *
 *   How I tested it:
 *    Ran pop_front_basic, pop_front_single, pop_front_empty, pop_front_all,
 *    and pop_front_negative via run_tests.py and confirmed in main.c that
 *    removed values and remaining list sizes matched expectations.
 */
int list_pop_front(List *list, int *out)
{
    if (list->head == NULL || list->size == 0) {
        return -1;
    }

    Node *removed = list->head;
    *out = removed->value;
    list->head = removed->next;
    free(removed);
    list->size--;
    return 0;
}


/* ============================================================================
 *  LEVEL 3: relinking anywhere in the list
 * ============================================================================ */

/*
 *  list_insert_at: insert a new node holding `value` at position `index`.
 *  Valid indexes are 0 .. size (index == size adds at the end).
 *  Return 0, or -1 if index > size or malloc fails (list unchanged).
 *
 *  YOUR NOTES
 *   Approach:
 *    Reject index > list->size with -1 before allocating. For index 0,
 *    delegate to list_push_front. Otherwise find the node at index - 1,
 *    allocate the new node, link new_node->next = prev->next first, then set
 *    prev->next = new_node, and increment list->size.
 *
 *   Edge cases I handled:
 *    Inserting at index 0 on empty and non-empty lists, inserting in the
 *    middle, inserting at index == size (end), inserting right before the
 *    last node, invalid indexes (index > size), and failed allocations.
 *
 *   How I tested it:
 *    Ran all insert_at test cases in run_tests.py (middle, head, end, empty,
 *    past_end, empty_bad, far, single, sequence, second_last) and checked
 *    the resulting list order and size in main.c.
 */
int list_insert_at(List *list, size_t index, int value)
{
    if (index > list->size) {
        return -1;
    }

    if (index == 0) {
        return list_push_front(list, value);
    }

    Node *prev = step_to_node(list, index - 1);
    Node *inserted = make_node(value, prev->next);
    if (inserted == NULL) {
        return -1;
    }

    prev->next = inserted;
    list->size++;
    return 0;
}


/*
 *  list_remove_at: remove the node at position `index`, store its value in
 *  *out, free it, and return 0. Valid indexes are 0 .. size - 1.
 *  Return -1 if index >= size (list and *out unchanged).
 *
 *  YOUR NOTES
 *   Approach:
 *    Check index >= list->size first and return -1 if invalid. For index 0,
 *    delegate to list_pop_front. Otherwise locate the node at index - 1,
 *    save target = prev->next, copy target->value to *out, link
 *    prev->next = target->next, free target, and decrement list->size.
 *
 *   Edge cases I handled:
 *    Empty list, index >= list->size, removing head, removing middle node,
 *    removing last node (prev->next becomes NULL), removing the only node,
 *    and repeated removals until empty or invalid.
 *
 *   How I tested it:
 *    Ran all remove_at tests in visible_tests.json (middle, head, last,
 *    single, at_size, empty, far, repeat_middle, repeat_last) and verified
 *    removed values and memory cleanup in main.c.
 */
int list_remove_at(List *list, size_t index, int *out)
{
    if (index >= list->size) {
        return -1;
    }

    if (index == 0) {
        return list_pop_front(list, out);
    }

    Node *prev = step_to_node(list, index - 1);
    Node *removed = prev->next;
    *out = removed->value;
    prev->next = removed->next;
    free(removed);
    list->size--;
    return 0;
}


/*
 *  list_reverse: reverse the list IN PLACE by changing next pointers.
 *  Don't create or free nodes, and don't change any value: the same nodes
 *  must end up in the opposite order. (Swapping values fails the tests.)
 *
 *  YOUR NOTES
 *   Approach:
 *    Maintain three pointers (prev = NULL, curr = list->head, next). In each
 *    step, save curr->next, point curr->next to prev, advance prev to curr
 *    and curr to next, then set list->head = prev when the loop finishes.
 *
 *   Edge cases I handled:
 *    Empty list, one-node list, two-node list, three-node list, 20-node
 *    list, duplicate values, and reversing twice to restore original order
 *    without allocating, freeing, or altering node values.
 *
 *   How I tested it:
 *    Executed all reverse tests in run_tests.py (three, two, one, empty,
 *    long, twice, duplicates) and checked in-place reversal in main.c.
 */
void list_reverse(List *list)
{
    Node *prev = NULL;
    Node *curr = list->head;

    while (curr != NULL) {
        Node *next = curr->next;
        curr->next = prev;
        prev = curr;
        curr = next;
    }

    list->head = prev;
}
