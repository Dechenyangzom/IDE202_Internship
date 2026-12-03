/*
 * main.c
 * One program that combines the main C topics from my learning:
 *   1. Pointers and pass by reference (swap)
 *   2. Structures (struct) and a union
 *   3. Dynamic memory (malloc, realloc, free)
 *   4. Functions that use pointers to work on arrays of structures
 *   5. File handling (fopen, fprintf, fscanf, fclose)
 *   6. Storage class (static)
 */
#include <stdio.h>
#include <stdlib.h>   /* malloc, realloc, free */
#include <string.h>   /* strcpy */

/* ---------- Structure: groups different types under one name ---------- */
typedef struct {
    int id;
    char name[20];
    float marks;
} Student;

/* ---------- Union: all members share the SAME memory ----------
 * Only one member holds a valid value at a time. */
typedef union {
    int whole;
    float decimal;
} Number;

/* ---------- 1. Pass by reference ---------- */
/* Swap two integers using pointers, so the caller's variables change. */
void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

/* ---------- 6. static storage class ----------
 * A static local variable keeps its value between function calls. */
int nextId(void) {
    static int counter = 100;   /* set once, not reset on every call */
    counter++;
    return counter;
}

/* ---------- 4. Functions working on a dynamic array of structures ---------- */

/* Add a student to the array. The array may need to grow, so we receive the
 * ADDRESS of the array pointer (Student **list) to be able to change it.
 * Returns 1 on success, 0 on failure. */
int addStudent(Student **list, int *count, const char *name, float marks) {
    /* realloc grows the array by one element and keeps the old data.
     * Use a temporary pointer so a failure does not lose the old memory. */
    Student *temp = realloc(*list, (*count + 1) * sizeof(Student));
    if (temp == NULL) {
        return 0;
    }
    *list = temp;

    (*list)[*count].id = nextId();           /* unique id from the static counter */
    strcpy((*list)[*count].name, name);      /* copy the text into the char array */
    (*list)[*count].marks = marks;
    (*count)++;                              /* one more student stored */
    return 1;
}

/* Print all students. The array is only read, so a plain pointer is enough. */
void printStudents(const Student *list, int count) {
    for (int i = 0; i < count; i++) {
        printf("  ID %d | %-8s | %.1f\n", list[i].id, list[i].name, list[i].marks);
    }
}

/* Return a pointer to the student with the highest marks (NULL if empty). */
Student *findTopStudent(Student *list, int count) {
    if (count == 0) {
        return NULL;
    }
    Student *top = &list[0];                 /* & gives the address of the first student */
    for (int i = 1; i < count; i++) {
        if (list[i].marks > top->marks) {    /* -> accesses a member through a pointer */
            top = &list[i];
        }
    }
    return top;
}

/* ---------- 5. File handling ---------- */

/* Write all students to a text file. Returns 1 on success, 0 on failure. */
int saveToFile(const char *filename, const Student *list, int count) {
    FILE *fp = fopen(filename, "w");         /* "w" = write (creates or overwrites) */
    if (fp == NULL) {                        /* always check that the file opened */
        return 0;
    }
    for (int i = 0; i < count; i++) {
        fprintf(fp, "%d %s %.1f\n", list[i].id, list[i].name, list[i].marks);
    }
    fclose(fp);                              /* close the file to save the data */
    return 1;
}

/* Read students back from the file into the dynamic array. Returns the count. */
int loadFromFile(const char *filename, Student **list) {
    FILE *fp = fopen(filename, "r");         /* "r" = read */
    if (fp == NULL) {
        return 0;
    }
    int count = 0;
    Student s;
    /* fscanf returns the number of values read; 3 means one full record. */
    while (fscanf(fp, "%d %19s %f", &s.id, s.name, &s.marks) == 3) {
        Student *temp = realloc(*list, (count + 1) * sizeof(Student));
        if (temp == NULL) {
            break;
        }
        *list = temp;
        (*list)[count++] = s;                /* copy the record into the array */
    }
    fclose(fp);
    return count;
}

int main(void) {
    /* ===== Pointers: swap ===== */
    int a = 3, b = 7;
    printf("Before swap: a = %d, b = %d\n", a, b);
    swap(&a, &b);
    printf("After swap:  a = %d, b = %d\n\n", a, b);

    /* ===== Union: members share memory ===== */
    Number n;
    n.whole = 42;
    printf("Union as int:   %d\n", n.whole);
    n.decimal = 3.5f;                        /* overwrites the same memory */
    printf("Union as float: %.1f (the int value is no longer valid)\n", n.decimal);
    printf("Size of union: %zu bytes (not 8), size of struct Student: %zu bytes\n\n",
           sizeof(Number), sizeof(Student));

    /* ===== Dynamic array of structures ===== */
    Student *students = NULL;                /* start with no memory at all */
    int count = 0;

    addStudent(&students, &count, "Dechen", 85.5f);
    addStudent(&students, &count, "Karma", 78.0f);
    addStudent(&students, &count, "Pema", 91.0f);

    printf("Students in memory:\n");
    printStudents(students, count);

    Student *top = findTopStudent(students, count);
    if (top != NULL) {
        printf("Top student: %s (%.1f)\n\n", top->name, top->marks);
    }

    /* ===== Save to a file, then load it back ===== */
    if (!saveToFile("students.txt", students, count)) {
        printf("Could not write the file\n");
        free(students);
        return 1;
    }
    printf("Saved %d students to students.txt\n", count);

    free(students);                          /* release the old array... */
    students = NULL;                         /* ...and avoid a dangling pointer */
    count = loadFromFile("students.txt", &students);

    printf("Loaded %d students from the file:\n", count);
    printStudents(students, count);

    /* ===== Clean up ===== */
    free(students);                          /* every malloc/realloc needs a free */
    students = NULL;
    return 0;
}