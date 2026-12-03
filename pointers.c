/*
 * pointers.c
 * A simple program showing the basics of pointers in C:
 *   1. Address-of (&) and dereference (*)
 *   2. Passing pointers to a function (call by reference)
 *   3. Dynamic memory with malloc and free
 */
#include <stdio.h>
#include <stdlib.h>   /* malloc and free */

/* Swap two numbers. The parameters are pointers, so the function
 * changes the caller's variables. With normal (by-value) parameters
 * the swap would only change copies. */
void swap(int *a, int *b) {
    int temp = *a;    /* read the value that a points to */
    *a = *b;          /* write b's value into a's variable */
    *b = temp;        /* write the old value of a into b's variable */
}

int main(void) {
    /* ---------- 1. Basics: & and * ---------- */
    int age = 20;
    int *p = &age;    /* p is a pointer; it stores the ADDRESS of age */

    printf("Value of age:           %d\n", age);
    printf("Address of age (&age):  %p\n", (void *)&age);
    printf("Value stored in p:      %p (same address)\n", (void *)p);
    printf("Value p points to (*p): %d\n", *p);

    *p = 25;          /* changing *p changes age, because p points to age */
    printf("After *p = 25, age is:  %d\n\n", age);

    /* ---------- 2. Pass by reference ---------- */
    int x = 3, y = 7;
    printf("Before swap: x = %d, y = %d\n", x, y);
    swap(&x, &y);     /* pass the addresses of x and y */
    printf("After swap:  x = %d, y = %d\n\n", x, y);

    /* ---------- 3. Dynamic memory ---------- */
    int n = 5;
    int *numbers = malloc(n * sizeof(int));   /* ask for space for 5 ints on the heap */
    if (numbers == NULL) {                    /* malloc returns NULL if it fails */
        printf("Memory allocation failed\n");
        return 1;
    }

    for (int i = 0; i < n; i++) {
        numbers[i] = (i + 1) * 10;            /* a pointer can be used like an array */
    }

    printf("Dynamic array: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", *(numbers + i));        /* *(numbers + i) is the same as numbers[i] */
    }
    printf("\n");

    free(numbers);    /* give the memory back so there is no memory leak */
    numbers = NULL;   /* avoid using a pointer to freed memory */

    return 0;
}