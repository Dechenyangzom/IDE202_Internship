/*
 * dynamic_memory.c
 * Shows dynamic memory allocation in C:
 *   malloc  - allocate memory
 *   calloc  - allocate memory and set it to zero
 *   realloc - change the size of allocated memory
 *   free    - release memory
 * The program asks for a number of marks, stores them in memory created
 * at run time, grows the array, and then frees it.
 */
#include <stdio.h>
#include <stdlib.h>   /* malloc, calloc, realloc, free */

int main(void) {
    int n = 3;

    /* ---------- 1. malloc ----------
     * Ask the system for space for n integers on the heap.
     * malloc does not set the memory to 0, so it holds garbage until we fill it. */
    int *marks = malloc(n * sizeof(int));
    if (marks == NULL) {                      /* always check: malloc returns NULL on failure */
        printf("Memory allocation failed\n");
        return 1;
    }

    /* Fill the array with sample values. */
    for (int i = 0; i < n; i++) {
        marks[i] = 60 + i * 10;               /* 60, 70, 80 */
    }

    printf("After malloc (%d values): ", n);
    for (int i = 0; i < n; i++) {
        printf("%d ", marks[i]);
    }
    printf("\n");

    /* ---------- 2. realloc ----------
     * Make the array bigger without losing the existing values.
     * Use a temporary pointer: if realloc fails it returns NULL, and if we
     * stored that straight into marks we would lose the original memory (a leak). */
    int newSize = 5;
    int *temp = realloc(marks, newSize * sizeof(int));
    if (temp == NULL) {
        printf("Memory reallocation failed\n");
        free(marks);                          /* release the old memory before leaving */
        return 1;
    }
    marks = temp;                             /* use the resized memory */

    marks[3] = 90;                            /* the two new positions are ours to fill */
    marks[4] = 100;

    printf("After realloc (%d values): ", newSize);
    for (int i = 0; i < newSize; i++) {
        printf("%d ", marks[i]);
    }
    printf("\n");

    /* ---------- 3. calloc ----------
     * Like malloc, but sets every byte to 0 and takes (count, size) arguments. */
    int *zeros = calloc(4, sizeof(int));
    if (zeros == NULL) {
        printf("Memory allocation failed\n");
        free(marks);
        return 1;
    }

    printf("After calloc (4 values):   ");
    for (int i = 0; i < 4; i++) {
        printf("%d ", zeros[i]);              /* all zeros */
    }
    printf("\n");

    /* ---------- 4. free ----------
     * Every malloc, calloc or realloc needs a matching free,
     * otherwise the memory leaks (it stays reserved but unreachable). */
    free(marks);
    free(zeros);
    marks = NULL;                             /* avoid a dangling pointer */
    zeros = NULL;

    printf("Memory freed.\n");
    return 0;
}