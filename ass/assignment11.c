#include <stdio.h>//standard io
#include <unistd.h>//for system call fork
#include <stdlib.h>//for  exits
#include <sys/wait.h>//for wait
#include<string.h>//for string operation

int validation(int argc,char *argv[],int *cmd_pos,int *count){
  int i = 0;
  while(i != argc){
    if(strcmp(argv[i],"|") == 0){
      argv[i] = NULL;
      cmd_pos[*count] = i + 1;
       (*count)++;
    }
    i++;
  }

  if(argv[cmd_pos[*count-1]] != NULL ){
    return 0;
  }else{
    return -1;
  }
}
int main(int argc,char *argv[]){
  if(argc < 2){
    printf(" Error: No arguments passed,Provide atleast one pipe  or more\n");
    return -1;
  }

  printf("%d\n",argc);

  int cmd_pos[argc];
  cmd_pos[0] = 1;
  int cmd_count = 1;
  if(validation(argc,argv,cmd_pos,&cmd_count) == -1){
    printf("Usage: ./pipe <command1> '|' <command2> '|' <command3> etc\n");
    return -1;
  }
int ret,status1;
 for(int i = 0 ;i < cmd_count;i++){
   int fd[2];
  if(i != (cmd_count-1) ){
  int status = pipe(fd);
  }
  int pid = fork();
  switch(pid){
    case -1:
    printf("Error ");
    return -1;
    case 0:
    {
      if(i != (cmd_count-1) ){
      close(fd[0]);//close the read end
      dup2(fd[1],STDOUT_FILENO);
      close(fd[1]);
      }
      if(execvp(argv[cmd_pos[i]],argv + cmd_pos[i])==-1){
        perror("Error ");
        exit(1);
      }
      exit(0);
    }
    break;
    default:
    {
      if(i != (cmd_count -1)){
      close(fd[1]);
      dup2(fd[0],STDIN_FILENO);
      close(fd[0]);
      }
      do{
        ret = waitpid(pid,&status1,WNOHANG);
      }while(ret ==0);
    }
    break;
  }
 }
 return 0;
}