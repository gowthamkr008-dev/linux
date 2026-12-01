#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>

#if 0
int main(){
  int fd[2],status;
  status = pipe(fd);
  if(status == -1){
    perror("Error ");
    return -1;
  }


  printf("%d , %d\n",fd[0],fd[1]);
  return 0;
}


#endif



#if 0

int main(){
  int fd[2],status,count =0;
  while(1){
    status = pipe(fd);
    if(status == -1){
      perror("Error ");
      break;
    }
    count++;
    printf("%d %d\n",fd[0],fd[1]);
  }
  printf("count %d\n",count);

}

#endif


#if 0


int main(){
  int fd[2],status,count =0;
    status = pipe(fd);
    if(status == -1){
      perror("Error ");
      return -1;
    }
    printf("%d %d\n",fd[0],fd[1]);

    char str[100],buff[100];
    int pid = fork();
    switch (pid)
    {
      case -1:
        perror("error ");
        return -1;
      case 0:
        printf("child reading : \n");
        /*when */
        read(fd[0],str,100);         //wait until the some data is present if present in the str it will start the reading the datas
        printf("child data : %s\n",str);
        break;
      
    default:
      printf("parent process : \n");
      printf("enter a data : ");
      scanf("%[^\n]",buff);
      write(fd[1],buff,strlen(buff) + 1);   // when the buff is full write will wait when the buff is empty 
      break;


    }
  
  
  
    return 0;
  
  }
 

#endif


#if 0

int main(){
  int fd[2],status,count =0;
    status = pipe(fd);
    if(status == -1){
      perror("Error ");
      return -1;
    }
    printf("%d %d\n",fd[0],fd[1]);

    char str[100],buff[100];
    int pid = fork();
    switch (pid)
    {
      case -1:
        perror("error ");
        return -1;
      case 0:
        printf("child reading : \nPID : %d\n",getpid());
        close(fd[1]);
        read(fd[0],str,100);         //wait until the some data is present if present in the str it will start the reading the datas
        printf("child data : %s\n",str);
        close(fd[0]);
        break;
      
    default:
    close(fd[0]);
      printf("parent process : \n");
      printf("enter a data : ");
      // scanf("%[^\n]",buff);
      // write(fd[1],buff,strlen(buff) + 1);   // when the buff is full write will wait when the buff is empty 
      close(fd[1]);
      break;


    }
  
  
  
    return 0;
  
  }
 
#endif


#if 1
//23 - 11 - 2026
// ls | wc

int main(){
  int fd[2],status,count =0;
   

    
    status = pipe(fd);
    if(status == -1){
      perror("Error ");
      return -1;
    }
    printf("%d %d\n",fd[0],fd[1]);

    char str[100],buff[100];
   

    int pid = fork();
    switch (pid)
    {
      case -1:
        perror("error ");
        return -1;
      case 0:
      printf("child reading WC : \n");
       close(fd[1]);
       dup2(fd[0],STDIN_FILENO);
       system("wc");
       close(fd[0]);
        break;
      
    default:
      close(fd[0]);
      printf("parent process : \n");
      dup2(fd[1],STDOUT_FILENO);
      system("ls");
      close(fd[1]);
      break;


    }


    return 0;
}


#endif


#if 1


#endif




#if 1


#endif




#if 1


#endif

