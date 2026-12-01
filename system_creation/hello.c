#include<stdio.h>
#include <stdlib.h>
 #include <unistd.h>

int main(){
   printf("PID: %d\n",getpid());
  printf("PPID: %d\n",getppid());
  printf("Hello world\n");
  while(1);
  return 0;
}