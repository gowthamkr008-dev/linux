#include<stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>

int main(){
  printf("New process PID : %d\n",getpid() );
  printf("new process PPID: %d\n",getppid());
  printf("hello world \n");

  return 0;
}