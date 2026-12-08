#include<stdio.h>
#include<sys/shm.h>
#include<string.h>

int main(){
  int sid;
  sid = shmget('A',20,IPC_CREAT|0666);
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

  return 0;
}