#include <stdio.h>
#include <string.h>
#include<fcntl.h>
#include<sys/syscall.h>
#include <unistd.h>
#include<stdlib.h>
#include<sys/wait.h>
#include<sys/shm.h>
#include <ctype.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>

void to_upper(char *str){
  int i =0;
  while(str[i] != '\0'){
    str[i] = toupper(str[i]);
    i++;
  }
}


int main(){


  int fd[2];
  int status = pipe(fd);
  
  if(status ==-1){
    perror("Error ");
    return -1;
  }



  int pid =fork();
  switch (pid)
  {
  case -1:
  printf("Fork Fail ");
  return -1;

  case 0:
  close(fd[1]);
  char str[50];
  read(fd[0],str,50);         //wait until the some data is present if present in the str it will start the reading the datas
  close(fd[0]);
  to_upper(str);

  int sid = shmget('A',50,IPC_CREAT|0666);
  char *ptr;
  ptr = shmat(sid,NULL,0);
  strcpy(ptr,str);
  break;
  
  default:{
    close(fd[0]);
    printf("Enter a string : ");
    char str[50];
    scanf("%s",str);
    write(fd[1],str,strlen(str)+1);
    close(fd[1]);
    mknod("fifo13", S_IFIFO | 0666, 0);
    int fd;
    fd = open("fifo13",O_RDONLY);
    if(fd == -1){
      perror("Error ");
      return -1;
    }
    
    read(fd,str,49);

    printf("output : \"%s\"\n",str);

      }
  break;
  }


  

  


  
}