/*
 * stacks.c
 * Two implementations of the same stack ADT (Abstract Data Type):
 *   1. Array stack       - fixed size, stored in one block of memory
 *   2. Linked-list stack - grows as needed, one node per element
 * A stack is LIFO (Last In, First Out): the last item pushed is the first popped.
 * Both versions have the same operations: init, isEmpty, push, pop.
 * Every operation is O(1).
 */
#include <stdio.h>
#include <stdlib.h>   /* malloc and free */

#define CAP 100       /* maximum number of items in the array stack */

/* ================= 1. ARRAY STACK ================= */

typedef struct {
    int data[CAP];    /* the items are stored here */
    int top;          /* index of the top item; -1 means the stack is empty */
} ArrayStack;

/* Start with an empty stack. */
void a_init(ArrayStack *s) {
    s->top = -1;
}

/* Returns 1 if the stack has no items, otherwise 0. */
int a_isEmpty(ArrayStack *s) {
    return s->top == -1;
}

/* Add x on top. Returns 1 on success, 0 if the array is full. */
int a_push(ArrayStack *s, int x) {
    if (s->top == CAP - 1) {      /* no space left: stack overflow */
        return 0;
    }
    s->top++;                     /* move top up one position */
    s->data[s->top] = x;          /* store the new item there */
    return 1;
}

/* Remove the top item and give it back through *out.
 * Returns 1 on success, 0 if the stack is empty (stack underflow). */
int a_pop(ArrayStack *s, int *out) {
    if (a_isEmpty(s)) {
        return 0;
    }
    *out = s->data[s->top];       /* read the top item */
    s->top--;                     /* move top down; the old value is simply ignored */
    return 1;
}

/* ================= 2. LINKED-LIST STACK ================= */

/* One node holds one item (ele) and a pointer to the node below it (next). */
typedef struct Node {
    int ele;
    struct Node *next;
} Node;

typedef struct {
    Node *head;       /* points to the top node; NULL means the stack is empty */
} LinkedStack;

/* Start with an empty stack. */
void l_init(LinkedStack *s) {
    s->head = NULL;
}

/* Returns 1 if the stack has no nodes, otherwise 0. */
int l_isEmpty(LinkedStack *s) {
    return s->head == NULL;
}

/* Add x on top by inserting a new node at the front of the list.
 * Returns 1 on success, 0 if memory could not be allocated. */
int l_push(LinkedStack *s, int x) {
    Node *n = malloc(sizeof(Node));   /* ask for memory for one node on the heap */
    if (n == NULL) {                  /* malloc returns NULL if it fails, so check it */
        return 0;
    }
    n->ele = x;                       /* store the item */
    n->next = s->head;                /* new node points to the old top */
    s->head = n;                      /* new node becomes the top */
    return 1;
}

/* Remove the top node and give back its item through *out.
 * Returns 1 on success, 0 if the stack is empty. */
int l_pop(LinkedStack *s, int *out) {
    if (l_isEmpty(s)) {
        return 0;
    }
    Node *n = s->head;        /* remember the node we are removing */
    *out = n->ele;            /* read its item */
    s->head = n->next;        /* the next node becomes the top */
    free(n);                  /* release the memory so there is no memory leak */
    return 1;
}

/* ================= TEST ================= */

int main(void) {
    ArrayStack a;
    LinkedStack l;
    a_init(&a);               /* pass the address (&) so the function can change the stack */
    l_init(&l);

    /* Push the same four values onto both stacks. */
    int values[] = {10, 20, 30, 40};
    for (int i = 0; i < 4; i++) {
        a_push(&a, values[i]);
        l_push(&l, values[i]);
    }

    /* Pop everything. Both stacks should give 40, 30, 20, 10.
     * Different inside, same behaviour from the outside. */
    printf("Popping from both stacks (should match):\n");
    int x, y;
    while (!a_isEmpty(&a) && !l_isEmpty(&l)) {
        a_pop(&a, &x);
        l_pop(&l, &y);
        printf("array: %d | linked: %d\n", x, y);
    }
    return 0;
}