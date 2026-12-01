#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>


#if 0
int main(){
  int pid;
  pid = fork();
  switch (pid)
  {
  case -1:
    printf("Failure\n");
    return -1;
  case 0:
    printf("child process\n");
    printf("child process %d\n",pid);
    // sleep(1);                   /*parent process done before the child process to adopted by init process or systememd */
    printf("PID child %d\n",getpid());
    printf("PPID child %d\n",getppid());
    printf("child done\n");
    break;
  default:
    printf("parent process\n");
    printf("parent PID: %d\n",pid); 
    //  sleep(15);   // won't get the any resources information the child termination
    //that why use wait system call
     printf("PID parent %d\n",getpid());
    printf("PPID parent %d\n",getppid());
   
  }

  return 0;
}
/*
it can be in any order 

*/
#endif


#if 0
int main(){
  int pid,status;
  pid = fork();
  switch (pid)
  {
  case -1:
  printf("error\n");
  return -1;
    
  case 0:
   printf("child process\n");
    printf("child process %d\n",pid);
    printf("PID child %d\n",getpid());
    printf("PPID child %d\n",getppid());
    printf("child done\n");
    // sleep(10);
    return 12;
    break;
  default:
    wait(&status);
    printf("parent process\n");
    printf("status : %d\n",status);
    printf("parent PID: %d\n",pid); 
    printf("PID parent %d\n",getpid());
    printf("PPID parent %d\n",getppid());
  }
}

#endif


#if 0
/*normal termination */

int main(){
  int pid,status,*ptr = NULL;
  pid = fork();
  switch (pid)
  {
  case -1:
  printf("error\n");
  return -1;
    
  case 0:
   printf("child process\n");
    printf("child process %d\n",pid);
    printf("PID child %d\n",getpid());
    printf("PPID child %d\n",getppid());
    printf("child done\n");
    // sleep(10);
    return 12;
    break;
  default:
    wait(&status);
    printf("parent process\n");
    printf("status : %d\n",status);
    printf("parent PID: %d\n",pid); 
    printf("PID parent %d\n",getpid());
    printf("PPID parent %d\n",getppid());
    if(WIFEXITED(status) ){
      printf("normal termination");
      printf("status : %d\n",WIFEXITED(status));
    }
    if(WIFSIGNALED(status) ){
      printf("ubnormal termination ");
      printf("status %d\n",WTERMSIG(status) );
    }
  }
}

#endif



#if 1

/*ubnormal termination */
int main(){
  int pid,status,res,pc;
  pid = fork();
  switch (pid)
  {
  case -1:
  printf("error\n");
  return -1;
    
  case 0:
   printf("child process\n");
    printf("child process %d\n",pid);
    // res = 1/ 0;
    printf("PID child %d\n",getpid());
    printf("PPID child %d\n",getppid());
    printf("child done\n");
    // sleep(10);
    return 12;
    break;
  default:
  /*we need to wait for perticular child class use the waitpid */
     pc = wait(&status);
    printf("parent process\n");
    printf("status : %d\n",status);
    printf("parent PID: %d\n",pid); 
    printf("PID parent %d\n",getpid());
    printf("PPID parent %d\n",getppid());
    printf("PID of terminater child %d\n",pc);
     if(WIFEXITED(status) ){
      printf("normal termination");
      printf("status : %d\n",WIFEXITED(status));
    }
    if(WIFSIGNALED(status) ){
      printf("ubnormal termination ");
      printf("status %d\n",WTERMSIG(status) );
    }
  }
}

#endif