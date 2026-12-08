#include <stdio.h>//for printf scanf
#include <sys/wait.h>//only for wait
// #include <fcntl.h>
#include<unistd.h>//system calls  
#include<string.h>//string functions
#include<stdlib.h>//for exits

int arg_proper_pass(int argc,char *argv[],int *fip,int*secpip){
  int i = 0;
  *fip = -1;
  *secpip = -1;
  while(i != argc){
    if( (strcmp(argv[i],"|") == 0)&& *fip == -1){
      argv[i] = NULL;
      *fip = i+1;
    }else if((strcmp(argv[i],"|") ==0)&& *secpip == -1  ){
      argv[i] = NULL;
      *secpip = i+1;
    }
    i++;
  }

  if(*secpip != -1 &&  argv[*secpip] != NULL){
    return 1;
  }else {
    return -1;
  }
}

int main(int argc,char *argv[]){
  if(argc < 2){
    printf(" Error: No arguments passed Usage: ./three_pipes  <command1 > '|'   <command2> '|'  <command3 > \n");
    return -1;
  }


  int fip_ind,sep_ind;
  if(arg_proper_pass(argc,argv,&fip_ind,&sep_ind) == -1){
    printf(" Error: Insufficient arguments passed Usage: ./pipe  <command1 > '|'   <command2> '|'  <command3 >\n");
    return -1;
  }


    int status1,status3,status4,status5;
    
    int fd1[2];
    status1 = pipe(fd1);
    if(status1 == -1){
      perror("Error  ");
      return -1;
    }
    
    int fd2[2];
    int status2 = pipe(fd2);
    if(status2 == -1){
      perror("Error ");
      return -1;
    }
    
    int pid1 = fork();
    if(pid1 == 0){ // child 1
      close(fd1[0]);//close read end
      close(fd2[0]);//close
      close(fd2[1]);
      int dup1 =dup(STDOUT_FILENO);
      int dup_1 = dup2(fd1[1],STDOUT_FILENO);
      close(fd1[1]);
      if(execvp(argv[1],argv + 1)==-1){
        perror("error ");
        exit(1);
      }     
      exit(0);
    }else if(pid1 < 0){
      perror ("Error ");
      return -1;
    }//parent


  int pid2 = fork();
    if(pid2 == 0){
      close(fd1[1]);
      close(fd2[0]);
      int dup_stin = dup(STDIN_FILENO);
      int d_stdin = dup2(fd1[0],STDIN_FILENO);
      close(fd1[0]);

      int dup_stdout = dup(STDOUT_FILENO);
      int d_stdout = dup2(fd2[1],STDOUT_FILENO);
      close(fd2[1]);

      if(execvp(argv[fip_ind],argv + fip_ind) == -1){
        perror("Error ");
        exit(1);
      }
      exit(0);
    }else if(pid2 < 0){
      perror("Error ");
      return -1;
    }


    int pid3 =fork();
    if(pid3 == 0){
      close(fd1[0]);
      close(fd1[1]);
      close(fd2[1]);
      int d_std = dup(STDIN_FILENO);
      int dup_s = dup2(fd2[0],STDIN_FILENO);
      close(fd2[0]);

      if(execvp(argv[sep_ind],argv + sep_ind) == -1){
        printf("Error ");
        exit(1);
      }
      exit(0);
    }else if(pid3 < 0){
      perror ("Error ");
      return -1;
    }else{
      close(fd1[0]);
      close(fd1[1]);
      close(fd2[0]);
      close(fd2[1]);
    }



    int ret1,ret2,ret3;
    do{
      ret1 = waitpid(pid1,&status3,0);
      ret2 = waitpid(pid2,&status3,0);
      ret3 = waitpid(pid3,&status5,0);
    }while(ret1 == 0 || ret2 == 0 ||ret3 == 0);
    return 0;
}