#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>


int pipe_present(int argc,char *argv[],int *ind){
  int i = 0;
  
  //  int i =0;
  while(i != argc){
   if (strcmp(argv[i], "|") == 0){
    if(i == 1 || i == argc-1){
      return 0;
    }

      *ind = i+1;
      argv[i]  = NULL;
      return 1;
    }
    i++;
  }
  return 0;
}

int main(int argc,char *argv[]){
  if(argc < 2){
    printf(" Error: No arguments passed Usage: ./pipe   <command1 > '|'   <command2>  \n");
    return -1;
  }
  
  int ind;
  if(pipe_present(argc,argv,&ind) == 0){
    printf(" Error: No arguments passed Usage: ./pipe   <command1 > '|'   <command2>  \n");
    return -1;
  }
 
  int status;
  int fd[2];
  status = pipe(fd);
  if(status == -1){
    perror("Error  ");
    return -1;
  }
  int pid1 = fork();
  if(pid1 == 0){//child process
    close(fd[0]);
    int stdup = dup(STDOUT_FILENO);
    int s = dup2(fd[1],STDOUT_FILENO);
    close(fd[1]);
    if(execvp(argv[1],argv + 1) == -1 ){
      perror("error ");
      exit(1);
    }
  }else if(pid1 < 0){
    perror("Fork fail");
    return -1;
  }
  int pid2 =fork();
  if(pid2 == 0){
    close(fd[1]);
    int std = dup(STDIN_FILENO);
    int d = dup2(fd[0],STDIN_FILENO);
    if(execvp(argv[ind],argv + ind) == -1){
      perror("Error ");
      exit(1);
    }
    exit(0);
  }else if(pid2 < 0){
    printf("fork fails");
    return -1;
  }else{
    close(fd[0]);
    close(fd[1]);
  }



  waitpid(pid1,NULL,WNOWAIT);
  waitpid(pid2,NULL,WNOWAIT);
  return 0;
  }