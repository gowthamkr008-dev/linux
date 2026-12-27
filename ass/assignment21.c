#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

typedef struct thread_data
{
    short m1_row, m1_col, m2_col;
    int **matrix1, **matrix2, **result;
    short cur_row;
} Thread_data_t;

int **alloc_matrix(short r, short c)
{
    int **a = malloc(r * sizeof(int *));
    for (short i = 0; i < r; i++)
        a[i] = calloc(c, sizeof(int));
    return a;
}

void free_matrix(int **a, short r)
{
    for (short i = 0; i < r; i++)
        free(a[i]);
    free(a);
}

void read_matrix(int **a, short r, short c)
{
    for (short i = 0; i < r; i++)
        for (short j = 0; j < c; j++)
            scanf("%d", &a[i][j]);
}

void *multiply(void *arg)
{
    Thread_data_t *d = arg;
    short i = d->cur_row;

    for (short j = 0; j < d->m2_col; j++)
        for (short k = 0; k < d->m1_col; k++)
            d->result[i][j] += d->matrix1[i][k] * d->matrix2[k][j];
    return NULL;
}

int main(void)
{
    short m, n, r, p;

    printf("Enter M1 rows and columns\n");
    scanf("%hd %hd", &m, &n);
    printf("Enter M2 rows and columns\n");
    scanf("%hd %hd", &r, &p);

    if (n != r)
    {
        printf("Error : M1 columns must be equal to M2 rows\n");
        return 1;
    }

    int **a = alloc_matrix(m, n);
    int **b = alloc_matrix(n, p);
    int **res = alloc_matrix(m, p);

    printf("Enter M1 values\n");
    read_matrix(a, m, n);
    printf("Enter M2 values\n");
    read_matrix(b, n, p);

    pthread_t t[m];
    Thread_data_t d[m];

    for (short i = 0; i < m; i++)
    {
        d[i] = (Thread_data_t){m, n, p, a, b, res, i};
        pthread_create(&t[i], NULL, multiply, &d[i]);
    }

    for (short i = 0; i < m; i++)
        pthread_join(t[i], NULL);

    printf("Result is\n");
    for (short i = 0; i < m; i++)
    {
        for (short j = 0; j < p; j++)
            printf("%d ", res[i][j]);
        printf("\n");
    }

    free_matrix(a, m);
    free_matrix(b, n);
    free_matrix(res, m);
    return 0;
}