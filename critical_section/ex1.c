#include<stdio.h>
#include <pthread.h>
  #include <unistd.h>
#include <stdlib.h>
 #include <semaphore.h>


#if 0
//7-12-26
pthread_mutex_t mutex;
void *function1(void *ptr){
  static int count;

   while(1){

    //the function complete the thread has been locked until the function
   pthread_mutex_lock(&mutex);//context switching not happen in othrer thread until this thread will done the entire process 


   count = 0;
   count += 5;
   count += 10;
   printf("%d \n",count);
   pthread_mutex_unlock(&mutex);
  }
  printf("\n");
}

int main(){
  pthread_mutex_init(&mutex,NULL);
  // both function execute s
  pthread_t tid1,tid2;
  pthread_create(&tid1,NULL,function1,NULL);
  pthread_create(&tid2,NULL,function1,NULL);
 pthread_join(tid1,NULL);
 pthread_join(tid2,NULL);
 printf("main terminating\n");
 return 0;
}


#endif



#if 0
//time take the 5 second
void *function1(void *ptr){
  printf("%ld\n",pthread_self());
 for(int i=0;i<5;i++){
  // pthread_self   obtain the id of caller thread
  printf("%d\n",i);
  sleep(1);
 }
}
int main(){
  // both function execute s
  pthread_t tid1[5],tid2;
  for(int i =0;i< 5;i++){
  pthread_create(&tid1[i],NULL,function1,NULL);
  // printf("\n");
  }

  for(int i =0;i<5;i++){
  pthread_join(tid1[0],NULL);//wait till the function complete the process 
  }

  printf("Main thread is terminate\n");
  return 0;
}


#endif


#if 0
//use mutux lock and unlock

//any one thread execute start lock the critical section run the function fully then unlock the section
//then start 

pthread_mutex_t mutex;
void *function1(void *ptr){

  pthread_mutex_lock(&mutex);
  printf("%ld\n",pthread_self());
 for(int i=0;i<5;i++){
  // pthread_self   obtain the id of caller thread
  printf("%d\n",i);
  sleep(1);
 }

 pthread_mutex_unlock(&mutex);
}
int main(){
  // both function execute s
  pthread_t tid1[5],tid2;
  pthread_mutex_init(&mutex,NULL);
  for(int i =0;i< 5;i++){
  pthread_create(&tid1[i],NULL,function1,NULL);
  // printf("\n");
  }

  for(int i =0;i<5;i++){
  pthread_join(tid1[i],NULL);//wait till the function complete the process 
  }

  printf("Main thread is terminate\n");
  return 0;
}



#endif



#if 0 
/*
124852558100160 -> 0
124852549707456 -> 5
124852549707456 -> 10
124852558100160 -> 10
main terminating


t1 print execute1,execute count then t2 print execute1 inc count
then print t1 execute and t2 execute print2


*/


pthread_mutex_t mutex;
void *function1(void *ptr){
  static int count;
  pthread_mutex_lock(&mutex);//there is no contact switching 
   printf("%ld -> %d\n",pthread_self(),count);;
   count += 5;
   sleep(2);
   printf("%ld -> %d\n",pthread_self(),count);;
   pthread_mutex_unlock(&mutex);


  }

int main(){
  pthread_mutex_init(&mutex,NULL);
  // both function execute s
  pthread_t tid1,tid2;
  pthread_create(&tid1,NULL,function1,NULL);
  pthread_create(&tid2,NULL,function1,NULL);
 pthread_join(tid1,NULL);
 pthread_join(tid2,NULL);
 printf("main terminating\n");
 return 0;
}

#endif


#if 0
sem_t sem;
pthread_mutex_t mutex;
void *function1(void *ptr){
  static int count;

   while(1){
    sem_wait(&sem);

    count = 0;
   count += 5;
   count += 10;
   printf("%ld - > %d \n",pthread_self(),count);
    sem_post(&sem);

  }
  printf("\n");
}

int main(){

  //multiple thread the execute use the sem init
  sem_init(&sem,0,1); //1 means number of thread can enter section 
  pthread_t tid1,tid2;
  pthread_create(&tid1,NULL,function1,NULL);
  pthread_create(&tid2,NULL,function1,NULL);
 pthread_join(tid1,NULL);
 pthread_join(tid2,NULL);
 printf("main terminating\n");
 return 0;
}

#endif



#if 0

sem_t sem;
void *function1(void *ptr){

  sem_wait(&sem);
  printf("%ld\n",pthread_self());
 for(int i=0;i<5;i++){
  // pthread_self   obtain the id of caller thread
  printf("%d\n",i);
  sleep(1);
 }
sem_post(&sem);
}
int main(){
  // both function execute s
  pthread_t tid1[5],tid2;
  sem_init(&sem,1,2);//based on the second value number of thread will run will be finalised 
  for(int i =0;i< 5;i++){
  pthread_create(&tid1[i],NULL,function1,NULL);
  // printf("\n");
  }

  for(int i =0;i<5;i++){
  pthread_join(tid1[i],NULL);//wait till the function complete the process 
  }

  printf("Main thread is terminate\n");
  return 0;
}



#endif


#if 1
//8-12-2026
sem_t sem;
int x,y,sum;
void *read_date(void *ptr){
  printf("enter two numbers: ");
  scanf("%d %d",&x,&y);
  sem_post(&sem);

 }


 void *add_num(void *ptr){
  sem_wait(&sem);
  sum = x + y;
  printf("Sum : %d\n",sum);
 }

int main(){
  // both function execute s
  pthread_t tid1[5],tid2;
  sem_init(&sem,0,0);//already the counter is zeor when wait will wait that time initial the post to increment as 1 that time wait relese the resouse the no execue the second thread
  // sem_init(&sem,1,2);//based on the second value number of thread will run will be finalised 
  pthread_create(&tid1[0],NULL,read_date,NULL);
  pthread_create(&tid1[1],NULL,add_num,NULL);
  
  pthread_join(tid1[0],NULL);//wait till the function complete the process 
  pthread_join(tid1[1],NULL);//wait till the function complete the process 

  printf("Main thread is terminate\n");
  return 0;
}



#endif



#if 1


#endif


#if 1


#endif



#if 1


#endif


#if 1


#endif



#if 1


#endif


#if 1


#endif



#if 1


#endif


#if 1


#endif



#if 1


#endif


#if 1


#endif



#if 1


#endif


#if 1


#endif



#if 1


#endif


#if 1


#endif



#if 1


#endif


#if 1


#endif



#if 1


#endif


#if 1


#endif



#if 1


#endif


#if 1


#endif



#if 1


#endif


#if 1


#endif



#if 1


#endif


#if 1


#endif



#if 1


#endif


#if 1


#endif



#if 1


#endif


#if 1


#endif



#if 1


#endif


#if 1


#endif



#if 1


#endif


#if 1


#endif



#if 1


#endif


#if 1


#endif



#if 1


#endif


#if 1


#endif



#if 1


#endif


#if 1


#endif



#if 1


#endif


#if 1


#endif



#if 1


#endif


#if 1


#endif



#if 1


#endif