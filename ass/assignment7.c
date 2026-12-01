#include <stdio.h>
#include <sys/wait.h>
// #include <errno.h>
// #include <fcntl.h>
#include <unistd.h>// for exec 


int main(int argc,char *argv[]){
  if(argc != 2){
    printf("Invalid argument ");
    printf("./a.out <command line>\n");
    return -1;
  }

  int status;
  // char *arg[] = {argv[1],NULL};
  int pid = fork();
  switch (pid)
  {
  case -1:
  printf("fork error : ");
  return -1;
    break;
  case 0://child
  execvp(argv[1],argv + 1);
  return 0;
  break;
  
  default: //parent msg
  printf("This is child process with id : %d\n",pid);
  wait(&status);
  if(WIFEXITED(status)){
    printf("Child exited with status %d\n",WIFEXITED(status));
  }else {
    printf("Ubnormal termination %d\n",WIFEXITED(status));
  }
  break;
  }
  
}