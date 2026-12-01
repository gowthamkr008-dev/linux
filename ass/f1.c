#include <stdio.h>
#include <stdint.h>

int main() {
    int a = 100;
    void *ptr = (void*)(intptr_t)a;
    int b = (int)(intptr_t)ptr;
    printf("%d\n", b);
    return 0;
}