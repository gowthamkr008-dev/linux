#include<stdio.h>
#include <pthread.h>
  #include <unistd.h>
#include <stdlib.h>

#if 0
//gcc threads.c -lpthread
//1-12-26


//based on scheduling output will geting
void *function1(void *ptr){
  while(1){//execute continously till the main thread terminating
    putchar('A');
  }
  printf("\n");
}
void *function2(void *ptr){
  while(1){//execute continously till the main thread terminating
    putchar('*');
  }
  printf("\n");
}
int main(){
  // both function execute s
  pthread_t tid;
  pthread_create(&tid,NULL,function1,NULL);
  pthread_create(&tid,NULL,function2,NULL);
  // sleep(1);
  printf("Main thread is terminate\n");
  return 0;
}


#endif

#if 0

void *function1(void *ptr){
  while(1){
    putchar('A');
  }
  printf("\n");
}
void *function2(void *ptr){
  while(1){
    putchar('*');
  }
  printf("\n");
}
int main(){
  // both function execute s
  pthread_t tid1,tid2;
  pthread_create(&tid1,NULL,function1,NULL);
  pthread_create(&tid2,NULL,function2,NULL);
 pthread_join(tid1,NULL);//wait till the function complete the process 
 pthread_join(tid2,NULL);


  printf("Main thread is terminate\n");
  return 0;
}
#endif

#if 0

void *function1(void *ptr){
  printf("%s\n",(char *)ptr);
}
int main(){
  char *str = "hello world";
  // both function execute s
  pthread_t tid1,tid2;
  pthread_create(&tid1,NULL,function1,str);
  pthread_join(tid1,NULL);//wait till the function complete the process 


  printf("Main thread is terminate\n");
  return 0;
}

#endif

#if 0

void *function1(void *ptr){
  int sum =0;
 sum = *(int*)(ptr + 0) + *(int*)(ptr+ 4) + *(int*)(ptr + 8);
printf("%d\n",sum);
}
int main(){
  int arr[] = {10,20,30,40};
  // both function execute s
  pthread_t tid1,tid2;
  pthread_create(&tid1,NULL,function1,arr);
  pthread_join(tid1,NULL);//wait till the function complete the process 


  printf("Main thread is terminate\n");
  return 0;
}

#endif

#if 0
void *function1(void *ptr){
  int *arr = ptr;
  int sum = arr[0] + arr[1] + arr[2];
  printf("%d\n",sum);
}
int main(){
  int arr[] = {10,20,30,40};
  // both function execute s
  pthread_t tid1,tid2;
  pthread_create(&tid1,NULL,function1,arr);
  pthread_join(tid1,NULL);//wait till the function complete the process 


  printf("Main thread is terminate\n");
  return 0;
}

#endif

#if 0

void *function1(void *ptr){
   int *arr = ptr;
  static int sum ;
  sum= arr[0] + arr[1] + arr[2];
  return &sum;
}
int main(){
  int arr[] = {10,20,30,40};
  // both function execute s
  int *sum;
  pthread_t tid1,tid2;
  pthread_create(&tid1,NULL,function1,arr);
  pthread_join(tid1,(void **)&sum);//using this to get the return value of the string
  printf("sum : %d\n",*sum);
  printf("Main thread is terminate\n");
  return 0;
}


#endif

#if 0

void *function1(void *ptr){
   int *arr = ptr;
  int *sum  = malloc(4);
  *sum= arr[0] + arr[1] + arr[2];
  return sum;
}
int main(){
  int arr[] = {10,20,30,40};
  // both function execute s
  int *sum;
  pthread_t tid1,tid2;
  pthread_create(&tid1,NULL,function1,arr);
  pthread_join(tid1,(void **)&sum);//using this to get the return value of the string
  printf("sum : %d\n",*sum);
  free(sum);
  printf("Main thread is terminate\n");
  return 0;
}

#endif
#if 0

void *function1(void *ptr){
  int *sum = malloc(4);
  *sum = 1;
  int *num = (int*)ptr;
  while(*num){
    *sum *= *num;
    *num -= 1;
  }
return sum;




  return sum;
}
int main(){
  int arr[] = {5};
  // both function execute s
  int num =4;
  int *sum;
  pthread_t tid1,tid2;
  pthread_create(&tid1,NULL,function1,&num);
  pthread_join(tid1,(void **)&sum);//using this to get the return value of the string
  printf("sum : %d\n",*sum);
  free(sum);
  printf("Main thread is terminate\n");
  return 0;
}

#endif

#if 0
//3-12-26
void *function1(void *ptr){
  while(1){//execute continously till the main thread terminating
    putchar('A');
    fflush(stdout);
    sleep(1);
  }
  printf("\n");
}

int main(){
  pthread_attr_t attr;
  pthread_attr_init(&attr);

  //it can continue until the function has to done 
  pthread_attr_setdetachstate(&attr,PTHREAD_CREATE_JOINABLE);
 
  pthread_t tid;
  pthread_create(&tid,NULL,function1,NULL);
  //when use this join  will wait the function terminate till main function wait
   pthread_join(tid,NULL);//without this it will run until the main terminate
  sleep(5);
  // sleep(1);
  printf("Main thread is terminate\n");
  return 0;
}



#endif

#if 0
void *function1(void *ptr){
  while(1){//execute continously till the main thread terminating
    putchar('A');
    fflush(stdout);//clear the buffer
    sleep(1);
  }
  printf("\n");
}

int main(){
  pthread_attr_t attr;
  pthread_attr_init(&attr);

  //it can continue until the function has to done 
  pthread_attr_setdetachstate(&attr,PTHREAD_CREATE_DETACHED);
 
  pthread_t tid;
  pthread_create(&tid,&attr,function1,NULL);
 
   pthread_join(tid,NULL);//it cant wait because the state of thread is detachable thread
  sleep(5);
  // sleep(1);
  printf("Main thread is terminate\n");
  pthread_attr_destroy(&attr);
  return 0;
}



#endif

#if 0
//to check which state the thread is it joinable or detachable
pthread_attr_t attr;

void *function1(void *ptr){
 int state;
 printf("Thread Function is running\n");
 pthread_attr_getdetachstate(&attr,&state);
 if(state == PTHREAD_CREATE_JOINABLE){
  printf("Joinable Thread\n");
 }else{
  printf("Detachable Thread\n");
 }
}

int main(){
  // pthread_attr_t attr;
  pthread_attr_init(&attr);

  pthread_attr_setdetachstate(&attr,PTHREAD_CREATE_JOINABLE);
 
  pthread_t tid;
  pthread_create(&tid,&attr,function1,NULL);
   pthread_join(tid,NULL);
  sleep(5);
  printf("Main thread is terminate\n");
  pthread_attr_destroy(&attr);
  return 0;
}




#endif

#if 0
pthread_attr_t attr;
void *function1(void *ptr){
 int state;
 printf("Thread Function is running\n");
 pthread_attr_getdetachstate(&attr,&state);
 if(state == PTHREAD_CREATE_JOINABLE){
  printf("Joinable Thread\n");
 }else{
  printf("Detachable Thread\n");
 }

 //use to changed to detached to joined
 pthread_attr_setdetachstate(&attr,PTHREAD_CREATE_JOINABLE);
 pthread_attr_getdetachstate(&attr,&state);
 if(state == PTHREAD_CREATE_JOINABLE){
  printf("Joinable Thread\n");
 }else{
  printf("Detachable Thread\n");
 }

}

int main(){
  // pthread_attr_t attr;
  pthread_attr_init(&attr);

  pthread_attr_setdetachstate(&attr,PTHREAD_CREATE_DETACHED);

 
  pthread_t tid;
  pthread_create(&tid,&attr,function1,NULL);
   pthread_join(tid,NULL);
  sleep(5);
  printf("Main thread is terminate\n");
  pthread_attr_destroy(&attr);
  return 0;
}



#endif

#if 0
pthread_attr_t  attr;
int main(){
  long unsigned int stack_size;
  pthread_attr_init(&attr);
  pthread_attr_getstacksize(&attr,&stack_size);

  printf("Stack size %lu Byte\n",stack_size);
  printf("Stack size %lu KB\n",stack_size / 1024);

  printf("Stack size %lu MB\n",stack_size/ (1024 *1024));

  printf("Main terminating\n");
  pthread_attr_destroy(&attr);

  return 0;
}


#endif

#if 0
pthread_attr_t  attr;
int main(){
  long unsigned int stack_size;
  pthread_attr_init(&attr);
  pthread_attr_setstacksize(&attr,1024 * 1024);//set the stack size
  pthread_attr_getstacksize(&attr,&stack_size);//get the stack size

  printf("Stack size %lu Byte\n",stack_size);//give in mb
  printf("Stack size %lu KB\n",stack_size / 1024);//convert to kb

  printf("Stack size %lu MB\n",stack_size/ (1024 *1024));//convert to mb

  printf("Main terminating\n");
  pthread_attr_destroy(&attr);

  return 0;
}


#endif
#if 0
//output based on the or kernal
void *function1(void *ptr){
 for(int i=0;i<5;i++){
  // pthread_self   obtain the id of caller thread
  printf("%lu -> %d\n",pthread_self(),i);
  sleep(1);
 }

//  pthread_self()  return the pid of the current 
}
int main(){
  // both function execute s
  pthread_t tid1[5],tid2;
  for(int i =0;i< 5;i++){
  pthread_create(&tid1[i],NULL,function1,NULL);
  // printf("\n");
  }

  // for(int i =0;i<5;i++){
  pthread_join(tid1[0],NULL);//wait till the function complete the process 
  // }

  printf("Main thread is terminate\n");
  return 0;
}

#endif

#if 0
//4-12-2026
void *function1(void *ptr){
  while(1){//execute continously till the main thread terminating
    putc('A',stderr);
    sleep(1);
  }
  printf("\n");
}

int main(){
  // both function execute s
  pthread_t tid;
  pthread_create(&tid,NULL,function1,NULL);
  // pthread_create(&tid,NULL,function2,NULL);
  sleep(3);
  pthread_cancel(tid);
  printf("cnacelling the thread\n");
  sleep(10);
  printf("Main thread is terminate\n");
  return 0;
}


#endif

#if 0
//man pthreads
int count;
void *function1(void *ptr){
  //  pthread_setcancelstate(PTHREAD_CANCEL_DISABLE,NULL);//desable the canceling thread using this function
  //  pthread_setcancelstate(PTHREAD_CANCEL_ENABLE,NULL);//enabling the canceling thread using this function
  //  pthread_setcanceltype(PTHREAD_CANCEL_ASYNCHRONOUS,NULL);//cancel immedietly
   pthread_setcanceltype(PTHREAD_CANCEL_DEFERRED,NULL);//cancel happen uppon executing few second cnacelation points

   while(1){
   count++;
  //  for(int i =0;i<0xfffffff;i++);
    sleep(1);
  }
  printf("\n");
}

int main(){
  // both function execute s
  pthread_t tid;
  pthread_create(&tid,NULL,function1,NULL);
  // pthread_create(&tid,NULL,function2,NULL);
  sleep(3);
  printf("Befor : %d\n",count);
  pthread_cancel(tid);
  printf("cancelling the thread\n");
  sleep(3);
   printf("1.After : %d\n",count);
  sleep(3);
   printf("1.After : %d\n",count);
  printf("Main thread is terminate\n");
  return 0;
}

#endif

#if 1
//man pthreads
int count;
void *function1(void *ptr){

   while(1){
   count = 0;
   count += 5;
   count += 10;
   printf("%d \n",count);
  }
  printf("\n");
}

int main(){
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