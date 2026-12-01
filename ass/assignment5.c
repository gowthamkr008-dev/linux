#include<stdio.h>
#include<sys/wait.h>
#include<unistd.h>
#include <fcntl.h>
#include<string.h>


int  write_state(char *buff){
  int  fd = open(buff,O_RDONLY);
  if(fd == -1){
    return -1;
  }
  char ch;
  while(read(fd,&ch,1)){  //read the first line
    if(ch == '\n'){
      break;
    }
  }


  char sta[6];    
  read(fd,sta,5);
  sta[5] = '\0';

  if(strcmp(sta,"State") == 0){
    write(1,sta,5);
    while(read(fd,&ch,1)){
      if(ch != '\n'){
        write(1,&ch,1);
      }else{
        break;
      }
    }
    printf("\n");
  }else{
    while(read(fd,&ch,1)){
      if(ch == '\n'){
        break;
      }
    }
    
    read(fd,sta,5);
    sta[5] = '\0';
    
    if(strcmp(sta,"State") == 0){
      write(1,sta,5);
      while(read(fd,&ch,1)){
        if(ch != '\n'){
          write(1,&ch,1);
        }else {
          break;
        }
      }
      printf("\n");
    }
  }
  close(fd);
  return 0;
}


int main(){
  int pid,fd;
  char buff[50];
  pid = fork();
  
  switch(pid){
    case-1:
    printf("fork fails\n");
    return -1;

    case 0 : {                                               //child 1
      printf("child created with pid: %d\n",getpid());
      sleep(10);
      sprintf(buff,"/proc/%d/status",getpid());
      if( write_state(buff) == -1){
        printf("failure\n");
      }
      printf("child terminated\n");
  }
  break;
  
  default:{                                               //parent 1
    sleep(20);
    //    sprintf(buff,"/proc/%d/status",getpid());
    // if( write_state(buff) == -1){
    //   printf("failure\n");
    // }
    // sleep(10);
    sprintf(buff,"/proc/%d/status",pid);
    
    if( write_state(buff) == -1){
      printf("failure\n");
    }
    
    int pid2 = fork();
    
    switch(pid2){          
      case -1:
      printf("fork fail\n");
      return -1;
      
      case 0:{                                                   //child 2
        int olpid =getppid();
        sleep(10);
        int npid = getppid();
        if(npid != olpid){
          printf("Process %d cleared by init  (After some time)",pid);
        }
      }
      break;
      
      default:                                                  //parent 2
      sleep(5);
      break;
    }
  }
  break;
}
return 0;
}