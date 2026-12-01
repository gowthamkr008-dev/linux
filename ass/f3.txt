#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>

int main(){
  int pid,status;
  pid = fork();
  switch (pid)
  {
  case -1:
  printf("forkfail\n");
  return -1;
    /* code */
    break;
  case 0:
  printf("child created with %d\n",getpid());
  sleep(5);
  
  default:
  while (waitpid(pid,&status,WNOHANG) == 0){
    printf("parent running\n");
    sleep(1);
  }
  if(WIFEXITED(status)){
    printf("child %d terminate normally with exit status %d parent terminating\n",pid,WEXITSTATUS(status));
  }
    break;
  }
}