#include <stdio.h>
#include <string.h>
#include<fcntl.h>
#include<sys/syscall.h>
#include <unistd.h>
#include<stdlib.h>
#include <sys/shm.h>


int main(){


  int sid = shmget('A',50,IPC_CREAT|0666);

  char *ptr;
  ptr = shmat(sid,NULL,0);
  
    
int left = 0,right = strlen(ptr) -1;
  while (left < right)
  {
    char ctemp = ptr[left];
    ptr[left] = ptr[right];
    ptr[right] = ctemp;
    left++;
    right--;
  }
  // printf("%s",ptr);
  int fd = open("fifo13",O_WRONLY);
  if(fd ==-1){
    perror ("Error ");
    return -1;
  }

  char str[50];
  write(fd,ptr,strlen(ptr));


  return 0;
}