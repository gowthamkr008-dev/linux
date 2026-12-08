#include<stdio.h>
#include<sys/shm.h>
#include<string.h>
#include<ctype.h>
#include<unistd.h>

void to_uppercase(char *str){
  int i=0;
  while(str[i] != '\0'){
    str[i] = toupper(str[i]);
    i++;
  }
}


int main(){
  int sid;
  char str[50];
  printf("Enter the String : ");
  scanf("%[^\n]",str);

  to_uppercase(str);
  // printf("%s ",str);
  sid = shmget('A',20,IPC_CREAT|0666);
  char *ptr;
  ptr = shmat(sid,NULL,0);
  strcpy(ptr,str);
  sleep(10);

  printf("Reversed String :      %s\n ",ptr);




}