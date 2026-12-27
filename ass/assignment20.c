#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <pthread.h>


typedef struct
{
    unsigned long int start;   
    unsigned long int end;     
    unsigned long int result;  
    
} thread_arg_t;

void *partial_factorial(void *arg)
{
    thread_arg_t *data = arg;
    unsigned long int i;

    data->result = 1;
    for (i = data->start; i <= data->end; i++)
        data->result *= i;

    return NULL;
}

unsigned long int max_input(void)
{
    unsigned long int n = 1, fact = 1;

    while (fact <= ULONG_MAX / (n + 1))
        fact *= ++n;

    return n;
}

int main(void)
{
    pthread_t tid[3];
    thread_arg_t args[3];
    unsigned long int num, i, chunk, rem, next = 1, fact = 1;
    long int value;            
    int err;

    printf("Enter the number\n");
    if (scanf("%ld", &value) != 1)
    {
        printf("Error : Please enter a valid number.\n");
        return 1;
    }
    if (value < 0)
    {
        printf("Error : Please enter positive values.\n");
        return 1;
    }

    num = value;
    if (num > max_input())
    {
        printf("Error : Please enter a value up to %lu.\n", max_input());
        return 1;
    }

    chunk = num / 3;
    rem = num % 3;

    for (i = 0; i < 3; i++)
    {
        args[i].start = next;
        args[i].end = next + chunk + (i < rem ? 1 : 0) - 1;
        next = args[i].end + 1;

        err = pthread_create(&tid[i], NULL, partial_factorial, &args[i]);
        if (err != 0)
        {
            perror("pthread_create: ");
            return 1;
        }
    }

    for (i = 0; i < 3; i++)
    {
        err = pthread_join(tid[i], NULL);
        if (err != 0)
        {
           perror("Pthread error : ");
            return 1;
        }
        fact *= args[i].result;
    }

    printf("factorial of %lu is %lu\n", num, fact);
    return 0;
}