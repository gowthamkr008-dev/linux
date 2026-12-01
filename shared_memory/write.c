#include <stdio.h>
#include <sys/shm.h>
#include <string.h>
 #include <unistd.h>

#if 0

//only write in this process in other process can read
int main(){
  int sid;
  sid = shmget('A',20,IPC_CREAT|0666);
  char *ptr;

  ptr = shmat(sid,NULL,0);

  char str[20];
  strcpy(ptr,"hello");
  
  shmdt(ptr);



  return 0;
}
#endif


#if 0
// first write then wait any changes occur in the pointer then print any changes occur in that pointer 

int main(){
  int sid;
  sid = shmget('A',20,IPC_CREAT|0666);
  char *ptr;


  ptr = shmat(sid,NULL,0);

  strcpy(ptr,"gowtham");
  char str[50];
  strcpy(str,ptr);
  while(strcmp(str,ptr)==0);
  printf("Reverse  : %s\n",ptr);
  
  // printf("\n");


  
  
  shmdt(ptr);



  return 0;
}
#endif


#if 0

//multiple time readable and writable
// from the user first read from the user the store in the process wait any changes occur in the pointer onccur rint then again ssk user a data for new like msg
int main(){
  int sid;
  sid  = shmget('A',20,IPC_CREAT|0666);

  char *ptr,str[20];

  ptr = shmat(sid,NULL,0);
  while(1){

    printf("Enter the data : ");
    scanf(" %[^\n]",ptr);
    strcpy(str,ptr);
    if(strcmp(str,"quit") == 0){
      break;
    }
    while(strcmp(str,ptr) == 0);
    printf("Reversed data : %s\n",ptr);
  }
  shmdt(ptr);
  return 0;
}

#endif

#if 1
int main(){
  int sid;
  sid  = shmget('A',20,IPC_CREAT|0666);

  char *ptr,str[20];

  ptr = shmat(sid,NULL,0);

    printf("Enter the data : ");
    scanf(" %[^\n]",ptr);
    strcpy(str,ptr);
    while(strcmp(ptr,str) == 0);
  shmdt(ptr);
  // shmctl(sid,IPC_RMID,NULL);
  return 0;
}


#endif

#if 1



#endif