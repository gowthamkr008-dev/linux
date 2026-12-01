#include <stdio.h>
#include <sys/shm.h>
#include <string.h>

#if 0
//readable 
//only read in other process can write
int main(){
  int sid;
  sid = shmget('A',20,IPC_CREAT|0666);
  char *ptr;

  ptr = shmat(sid,NULL,0);

  printf("%s\n",ptr);

  

    shmdt(ptr);



  return 0;
}
#endif



#if 0
//first read in another process the revese string the same pointer in this process done 
int main(){
  int sid;
  sid = shmget('A',20,IPC_CREAT|0666);
  char *ptr;

  ptr = shmat(sid,NULL,0);

  printf("%s\n",ptr);

  
int left = 0,right = strlen(ptr) -1;
  while (left < right)
  {
    char ctemp = ptr[left];
    ptr[left] = ptr[right];
    ptr[right] = ctemp;
    left++;
    right--;
  }

  

    shmdt(ptr);



  return 0;
}




#endif


#if 0
//this process read first time then reverse  then wait any changes occur in the pointer thenagain reverse and print then wait loop run until the user give the 
//quit option
int main(){
  int sid;
  sid = shmget('A',20,IPC_CREAT|0666);
  char *ptr,str[20];
  ptr = shmat(sid,NULL,0);

  while(1){
    printf("Data : %s\n",ptr);
    if(strcmp(ptr,"quit") == 0)
    break;
  
  
  int left = 0,right = strlen(ptr) -1;
  while (left < right)
  {
    char ctemp = ptr[left];
    ptr[left] = ptr[right];
    ptr[right] = ctemp;
    left++;
    right--;
  }
  strcpy(str,ptr);
  while (strcmp(ptr,str) == 0);
  

  }
   shmdt(ptr);
   return 0;


}

#endif

#if 0
//delete throw the command line
// ipcrm -m 0    delete use the ID
// ipcrm -M 0x41  delete use the hexa decimal
int main(){
  int sid;
  sid = shmget('A',20,IPC_CREAT|0666);
  char *ptr,str[20];
  ptr = shmat(sid,NULL,0);
  printf("Data : %s\n",ptr);
   
   shmdt(ptr);
   return 0;


}



#endif

#if 1

int main(){
  int sid;
  sid = shmget('A',20,IPC_CREAT|0666);
  char *ptr,str[20];
  ptr = shmat(sid,NULL,0);
  printf("Data : %s\n",ptr);
   int left = 0,right = strlen(ptr) -1;
  while (left < right)
  {
    char ctemp = ptr[left];
    ptr[left] = ptr[right];
    ptr[right] = ctemp;
    left++;
    right--;
  }
   
   shmdt(ptr);
   shmctl(sid,IPC_RMID,NULL); //delete throw the the program after reading it will be deleted
   return 0;


}
#endif