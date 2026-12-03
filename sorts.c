/*
 * sorts.c
 * Compares insertion sort and merge sort on two kinds of input:
 *   - a random array
 *   - a nearly sorted array
 * It counts comparisons (a machine-independent measure) and also times each run.
 *
 * Expected results from theory:
 *   Insertion sort: O(n) best case (nearly sorted), O(n^2) worst/average case
 *   Merge sort:     O(n log n) in every case, but needs O(n) extra memory
 */
#include <stdio.h>
#include <stdlib.h>   /* malloc, free, rand, srand */
#include <time.h>     /* clock, for timing */

#define N 20000       /* number of elements to sort */

long long cmp_count;  /* global counter: how many comparisons were made */

/* ---------- Insertion sort ----------
 * Take each element (key) and slide it left past every bigger element
 * until it reaches its correct place in the already sorted left part. */
void insertion_sort(int *a, int n) {
    for (int i = 1; i < n; i++) {
        int key = a[i];       /* the element to insert */
        int j = i - 1;        /* start comparing with the element to its left */
        /* ++cmp_count counts each comparison; the comma makes the test use a[j] > key */
        while (j >= 0 && (++cmp_count, a[j] > key)) {
            a[j + 1] = a[j];  /* shift the bigger element one place right */
            j--;
        }
        a[j + 1] = key;       /* drop the key into its place */
    }
}

/* ---------- Merge sort ----------
 * Divide and conquer: split the array in half, sort each half
 * recursively, then merge the two sorted halves. */

/* Merge the sorted parts a[l..m] and a[m+1..r] into one sorted part. */
void merge(int *a, int *tmp, int l, int m, int r) {
    int i = l;        /* position in the left half */
    int j = m + 1;    /* position in the right half */
    int k = l;        /* position in the temporary array */

    /* Repeatedly take the smaller front element of the two halves. */
    while (i <= m && j <= r) {
        cmp_count++;
        if (a[i] <= a[j]) {
            tmp[k++] = a[i++];
        } else {
            tmp[k++] = a[j++];
        }
    }
    /* One half is finished; copy whatever remains of the other. */
    while (i <= m) tmp[k++] = a[i++];
    while (j <= r) tmp[k++] = a[j++];

    /* Copy the merged result back into the original array. */
    for (k = l; k <= r; k++) {
        a[k] = tmp[k];
    }
}

void merge_sort(int *a, int *tmp, int l, int r) {
    if (l >= r) {                 /* base case: 0 or 1 element is already sorted */
        return;
    }
    int m = (l + r) / 2;          /* middle index */
    merge_sort(a, tmp, l, m);     /* sort the left half */
    merge_sort(a, tmp, m + 1, r); /* sort the right half */
    merge(a, tmp, l, m, r);       /* combine the two halves */
}

/* ---------- Test data ---------- */

/* Fill the array with random numbers. */
void fill_random(int *a, int n) {
    for (int i = 0; i < n; i++) {
        a[i] = rand() % 100000;
    }
}

/* Fill the array with 0,1,2,... (already sorted), then swap about 1%
 * of neighbouring pairs so it is only nearly sorted. */
void fill_nearly_sorted(int *a, int n) {
    for (int i = 0; i < n; i++) {
        a[i] = i;
    }
    for (int k = 0; k < n / 100; k++) {
        int i = rand() % (n - 1);
        int t = a[i];
        a[i] = a[i + 1];
        a[i + 1] = t;
    }
}

/* Run both sorts on the same data and print the results.
 * 'fill' is a function pointer: it chooses random or nearly sorted data. */
void run(const char *label, void (*fill)(int *, int)) {
    int *base = malloc(N * sizeof(int));   /* the original data */
    int *a    = malloc(N * sizeof(int));   /* a working copy to sort */
    int *tmp  = malloc(N * sizeof(int));   /* extra space used by merge sort */
    if (base == NULL || a == NULL || tmp == NULL) {   /* always check malloc */
        printf("malloc failed\n");
        exit(1);
    }
    fill(base, N);

    /* Insertion sort on a fresh copy of the data. */
    for (int i = 0; i < N; i++) a[i] = base[i];
    cmp_count = 0;
    clock_t t0 = clock();
    insertion_sort(a, N);
    printf("%-14s insertion sort: %10lld comparisons, %.3f s\n",
           label, cmp_count, (double)(clock() - t0) / CLOCKS_PER_SEC);

    /* Merge sort on the same original data, so the comparison is fair. */
    for (int i = 0; i < N; i++) a[i] = base[i];
    cmp_count = 0;
    t0 = clock();
    merge_sort(a, tmp, 0, N - 1);
    printf("%-14s merge sort:     %10lld comparisons, %.3f s\n",
           label, cmp_count, (double)(clock() - t0) / CLOCKS_PER_SEC);

    free(base);   /* release all memory to avoid leaks */
    free(a);
    free(tmp);
}

int main(void) {
    srand(42);    /* fixed seed so every run gives the same data */
    printf("Array size N = %d\n", N);
    run("random", fill_random);
    run("nearly sorted", fill_nearly_sorted);
    return 0;
}