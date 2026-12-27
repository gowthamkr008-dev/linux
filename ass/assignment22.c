#include <stdio.h>
#include <pthread.h>

enum { N = 500, T = 5 };

int global_sum = 0;
int global_max = 0;
pthread_mutex_t lock;

/* Each thread handles N / T elements */
void *sum_max(void *arg)
{
    int *part = arg;
    int sum = 0, max = part[0];

    for (int i = 0; i < N / T; i++)
    {
        sum += part[i];
        if (part[i] > max)
            max = part[i];
    }

    /* Critical section: update the global variables */
    pthread_mutex_lock(&lock);
    global_sum += sum;
    if (max > global_max)
        global_max = max;
    pthread_mutex_unlock(&lock);

    return NULL;
}

int main(void)
{
    int arr[N];
    pthread_t tid[T];

    for (int i = 0; i < N; i++)
        arr[i] = i + 1;

    pthread_mutex_init(&lock, NULL);

    for (int i = 0; i < T; i++)
        pthread_create(&tid[i], NULL, sum_max, &arr[i * (N / T)]);

    for (int i = 0; i < T; i++)
        pthread_join(tid[i], NULL);

    printf("Max = %d\n", global_max);
    printf("Sum = %d\n", global_sum);

    pthread_mutex_destroy(&lock);
    return 0;
}