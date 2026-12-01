#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>

#if 0

int main(){
  printf("before fork\n");
  fork();
  fork();
  fork();
  printf("after fork\n");
}

#endif

#if 0

int main(){
  int pid ;
  pid = fork();//fork will return the child pid
  switch (pid)
  {
  case -1:
    printf("fork fail\n");
    return -1;

  case 0:
    printf("child process : %d\n",pid);
    printf("child PID : %d\n",getpid());
    printf("child PPID : %d\n",getppid());
    sleep(10);
    printf("child done\n");
    break;
  
  default:
  printf("parent process\n");
  printf("parent PID %d\n",pid);
  // sleep(10);
  printf("PID parent %d\n",getpid());
  printf("PPID %d\n",getppid());
  }

  return 0;
}

#endif


#if 1


int main(){
  int pid ,status;
  pid = fork();//fork will return the child pid
  switch (pid)
  {
  case -1:
    printf("fork fail\n");
    return -1;

  case 0:
    printf("child process : %d\n",pid);
  
    printf("child PID : %d\n",getpid());
    printf("child PPID : %d\n",getppid());
      sleep(15);
    printf("child done\n");
    break;
  
  default:
  wait(NULL);
  printf("parent process\n");
  printf("parent PID %d\n",pid);
  // sleep(10);
  printf("PID parent %d\n",getpid());
  printf("PPID %d\n",getppid());
  }

  return 0;
}

#endif