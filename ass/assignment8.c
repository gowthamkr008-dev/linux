#include <stdio.h>
#include <sys/wait.h>
#include <stdlib.h>
// #include <errno.h>
// #include <fcntl.h>
#include <unistd.h>// for exec 


int main(){

  int status,pid;

  //create child process
  for(int i =1 ;i <=3 ;i++){
     pid = fork();
    switch (pid)
    {
    case -1:
    printf("fork fail\n");
    return -1;

    case 0:
    printf("Child %d with pid %d created \n",i,getpid());
    exit(i);
    
    default:
      break;
    }
  }

  int pid1,pid2,pid3,status1,status2,status3;
  
  
     pid1 = wait(&status1);
    if(WIFEXITED(status1)){
      printf("Child %d is terminated with code %d\n ",pid1,WEXITSTATUS(status1) );
    }else{
      printf("child terminated abnormally\n");
    }

    pid2 = wait(&status2);
    if(WIFEXITED(status2)){
      printf("Child %d is terminated with code %d\n ",pid2,WEXITSTATUS(status2) );
    }else{
      printf("child terminated abnormally\n");
    }

    pid3 = wait(&status3);
    if(WIFEXITED(status3)){
      printf("Child %d is terminated with code %d\n ",pid3,WEXITSTATUS(status3) );
    }else{
      printf("child terminated abnormally\n");
    }
    





  return 0;
}