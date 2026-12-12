/* Usage examples of malloc and free, matching new_delete_usage.cpp.
 *
 * Compile and run:
 *   gcc malloc_free_usage.c -o malloc_free_usage
 *   ./malloc_free_usage
 *
 * Expected output:
 *   --- 1. single variable ---
 *   *a = 5
 *   *b = 10
 *   --- 2. array ---
 *   sum = 30
 *   calloc sum = 0
 *   --- 3. struct ---
 *   Point at (3, 4)
 *   --- 4. struct array ---
 *   ps[0] = (0, 0)
 *   ps[1] = (0, 0)
 *   --- 5. check the return value ---
 *   allocation ok
 */
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int x;
    int y;
} Point;

int main(void)
{
    int i;

    /* 1. single variable: the size is written by hand, there is no initial-value syntax */
    printf("--- 1. single variable ---\n");
    int *a = malloc(sizeof(int));   /* uninitialized, assign before use */
    int *b = malloc(sizeof(int));
    if (a == NULL || b == NULL) {
        free(a);                    /* free(NULL) is safe */
        free(b);
        return 1;
    }
    *a = 5;
    *b = 10;                        /* initialize by hand */
    printf("*a = %d\n", *a);
    printf("*b = %d\n", *b);
    free(a);
    free(b);
    a = NULL;                       /* avoid a dangling pointer */
    b = NULL;

    /* 2. array: total size = count * element size, released with the same free */
    printf("--- 2. array ---\n");
    int *arr = malloc(5 * sizeof(*arr));
    if (arr == NULL)
        return 1;
    int sum = 0;
    for (i = 0; i < 5; i++) {
        arr[i] = i * i;
        sum += arr[i];
    }
    printf("sum = %d\n", sum);
    free(arr);                      /* no free[], the same free is used for arrays */
    arr = NULL;

    /* calloc: allocates count * size bytes and sets them to zero */
    int *zeros = calloc(4, sizeof(int));
    if (zeros == NULL)
        return 1;
    int zsum = 0;
    for (i = 0; i < 4; i++)
        zsum += zeros[i];
    printf("calloc sum = %d\n", zsum);
    free(zeros);
    zeros = NULL;

    /* 3. struct: no constructor is called, every field must be set by hand */
    printf("--- 3. struct ---\n");
    Point *p = malloc(sizeof(Point));
    if (p == NULL)
        return 1;
    p->x = 3;
    p->y = 4;
    printf("Point at (%d, %d)\n", p->x, p->y);
    free(p);                        /* no destructor is called */
    p = NULL;

    /* 4. struct array: every element must be initialized by hand */
    printf("--- 4. struct array ---\n");
    Point *ps = malloc(2 * sizeof(Point));
    if (ps == NULL)
        return 1;
    for (i = 0; i < 2; i++) {
        ps[i].x = 0;
        ps[i].y = 0;
        printf("ps[%d] = (%d, %d)\n", i, ps[i].x, ps[i].y);
    }
    free(ps);
    ps = NULL;

    /* 5. malloc returns NULL on failure, it does not throw */
    printf("--- 5. check the return value ---\n");
    int *buf = malloc(4 * sizeof(int));
    if (buf == NULL) {
        printf("allocation failed\n");
    } else {
        printf("allocation ok\n");
        free(buf);
    }

    return 0;
}
