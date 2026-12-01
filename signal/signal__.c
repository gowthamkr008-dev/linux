#include <stdio.h> 
#include <unistd.h>
#include <signal.h>
#include <stdlib.h>
#include <sys/wait.h>


#if 0
int main(){
  printf("fd %d\n",getpid());
  while(1);
  return 0;
}
#endif

#if 0
void my_function(int signum){
  printf("Got Signal : %d\n",signum);
  printf("i came my \n");
}
int main(){
  signal(SIGINT,my_function);
  printf("PID : %d\n",getpid());
  while (1)
  {
    printf("hello\n");
    sleep(1);
  }
  return 0; 
}

#endif

#if 0
//segmentation fault 
void my_function(int signum){
  printf("Got Signal : %d\n",signum);
  printf("i came my own function \n");
  _exit(0);                               //exit the operation at one time
}
int main(){
  signal(SIGSEGV,my_function);
  printf("PID : %d\n",getpid());
 int *ptr = NULL;
 *ptr = 123;
  return 0; 
}


#endif



#if 0
int count;
void my_function(int signum){
  count++;
  printf("count : %d\n",count);
  printf("Got Signal : %d\n",signum);
  printf("i came my own function\n");
  if(count == 5){
    signal(SIGINT,SIG_DFL); //goes to the default signal handling

  }

}
int main(){
  signal(SIGINT,my_function);
  printf("PID : %d\n",getpid());
  while (1)
  {
    printf("hello\n");
    sleep(1);
    }
  return 0; 
}


#endif



#if 0
int count;
void my_function(int signum){
  count++;
  printf("count : %d\n",count);
  printf("Got Signal : %d\n",signum);
  printf("i came my own function\n");
  if(count == 5){
    // signal(SIGINT,SIG_DFL); //goes to the default signal handling
    signal(SIGINT,SIG_IGN); //ignore the perticular signal 

  }

}
int main(){
  signal(SIGINT,my_function);
  printf("PID : %d\n",getpid());
  while (1)
  {
    printf("hello\n");
    sleep(1);
    }
  return 0; 
}


#endif


#if 0
void my_function(int signum){
 
  printf("Got Signal : %d\n",signum);

}
int main(){
  signal(SIGUSR1,my_function);
  signal(SIGUSR2,my_function);


  printf("PID : %d\n",getpid());
  while (1)
  {
    printf("hello\n");
    sleep(1);
    }
  return 0; 
}


#endif


#if 0


void my_function(int signum){
 
  printf("Got Signal : %d\n",signum);

}
int main(){
  signal(SIGUSR1,my_function);
  signal(SIGUSR2,my_function);


  printf("PID : %d\n",getpid());
  while (1)
  {
    // pause();//pause the 
    printf("hello\n");
    sleep(1);
    }
  return 0; 
}
#endif


#if 0
// 27-11-26
//sigaction
//working same as the signal program
struct sigaction new,old;

void my_function(int signum){
  printf("Gow signal : %d\n",signum);
  printf("i came to my own function \n");
}
int main(){
  new.sa_handler = my_function;
  sigaction(SIGINT,&new,NULL);
  printf("PID : %d\n",getpid());
  while(1){
    printf("hello\n");
    sleep(1);
  }
  return 0;
}


#endif


#if 0
//sigaction
//working same as the signal program
struct sigaction new,old;
int count;

void my_function(int signum){

  printf("Gow signal : %d\n",signum);
  printf("i came to my own function \n");
  printf("count : %d\n",count++);
  if(count == 5){
    sigaction(SIGINT,&old,NULL);//if reach to 5 it goes back to the older behavior in the sigint
  }
}
int main(){
  new.sa_handler = my_function;
  sigaction(SIGINT,&new,&old);
  printf("PID : %d\n",getpid());
  while(1){
    printf("hello\n");
    sleep(1);
  }
  return 0;
}

 

#endif


#if 0
//sigaction
//working same as the signal program
struct sigaction new,old;
int count;
void new_fun(int signum){
  printf("now i am in new handler\n");
}

void my_function(int signum){

  printf("Gow signal : %d\n",signum);
  printf("i came to my own function \n");
  printf("count : %d\n",count++);
  if(count == 5){
    old.sa_handler = new_fun;
    sigaction(SIGINT,&old,NULL);//if reach to 5 it goes back to the older behavior in the sigint
  }
}
int main(){
  new.sa_handler = my_function;
  sigaction(SIGINT,&new,&old);
  printf("PID : %d\n",getpid());
  while(1){
    printf("hello\n");
    sleep(1);
  }
  return 0;
}


#endif

#if 0
struct sigaction new,old;
int count;
void my_function(int signum,siginfo_t * s,void *ptr){

  printf("Gow signal : %d\n",signum);
  printf("PID : %d\n",s->si_pid);

}
int main(){
  // singinfo it is a struct to get the information of the signal pis ,address of where seg fault 
  new.sa_flags = SA_SIGINFO;
  new.sa_sigaction = my_function;
  sigaction(SIGINT,&new,&old);
  printf("PID : %d\n",getpid());
  while(1){
    printf("hello\n");
    sleep(1);
  }
  return 0;
}

#endif



#if 0
//parent get the signal from the  child when the chile terminate,stop,continue 
void my_function(int signum){
  printf("Got Signal %d\n",signum);
  printf("Child terminated \n");
}
int main(){
  signal(SIGCHLD,my_function);
  int pid  = fork();
  switch (pid)
  {
  case -1:
  return -1;
  case 0:
  printf("Child process\n");
  printf("%d\n",getpid());
  sleep(20);
  printf("child terminated\n");
  exit(0);
  
  default:
    printf("Parent process\n");
    while(1);
    printf("Parent exiting\n");
    break;
  }

  return 0;
}


#endif




#if 0
void my_function(int signum){
  printf("Got Signal %d\n",signum);
  printf("Child terminated \n");
}
void my_child(int signum){
  printf("got signal from parent \n");
}
int main(){
  signal(SIGCHLD,my_function);
  int pid  = fork();
  switch (pid)
  {
  case -1:
  return -1;
  case 0:
  signal(SIGUSR1,my_child);
  printf("Child process\n");
  printf("%d\n",getpid());
  sleep(20);
  printf("child terminated\n");
  exit(0);
  
  default:
    printf("Parent process\n");
    // while(1);
    // sleep(5);
    // kill(pid,SIGUSR1);
    pause();
    printf("Parent exiting\n");
    break;
  }

  return 0;
}

#endif

#if 0

void my_function(int signum){
  int status ,pid;
  pid = wait(&status);
  printf("Got Signal %d\n",signum);
  printf("Child terminated \n");
  printf("PID : %d\n",pid);
  printf("Exit status : %d\n",WEXITSTATUS(status));
}

int main(){
  signal(SIGCHLD,my_function);
  int pid  = fork();
  switch (pid)
  {
  case -1:
  return -1;
  case 0:
  printf("Child process\n");
  printf("%d\n",getpid());
  sleep(5);
  printf("child terminated\n");
  exit(10);
  
  default:
    printf("Parent process\n");
    // while(1);
    // sleep(5);
    // kill(pid,SIGUSR1);
    pause();
    printf("Parent exiting\n");
    break;
  }

  return 0;
}

#endif



#if 0

struct sigaction new,old;
int count;
void my_function(int signum,siginfo_t * s,void *ptr){

  printf("Gow signal : %d\n",signum);
  printf("PID : %d\n",s->si_pid);

}
int main(){
  // singinfo it is a struct to get the information of the signal pis ,address of where seg fault 
  new.sa_flags = SA_NOCLDSTOP; //parent not receive like a terminate,stop,continue  signals
  // SA_NOCLDSTOP  = parent will not receive the signal hen child stop/continue
  new.sa_sigaction = my_function;
  sigaction(SIGCHLD,&new,&old);
   int pid  = fork();
  switch (pid)
  {
  case -1:
  return -1;
  case 0:
  printf("Child process\n");
  printf("%d\n",getpid());
  sleep(20);
  printf("child terminated\n");
  exit(5);
  
  default:
    printf("Parent process\n");
    
    printf("Parent exiting\n");
    break;
  }


  return 0;
}

#endif


#if 0
//30.11.26

struct sigaction new,old;
int count;
void my_function(int signum,siginfo_t * s,void *ptr){

  printf("Gow signal : %d\n",signum);
  printf("PID : %d\n",s->si_pid);

}
int main(){
  //  new.sa_flags = SA_NOCLDWAIT;  //use to clear the source in the chile process
   new.sa_flags = SA_NOCLDSTOP; //child can't receive the signal when the cignal is stop or continue signal

  new.sa_sigaction = my_function;
  sigaction(SIGCHLD,&new,&old);
   int pid  = fork();
  switch (pid)
  {
  case -1:
  return -1;
  case 0:
  printf("Child process\n");
  printf("pid : %d\n",getpid());
  sleep(20);
  printf("child terminated\n");
  exit(5);
  
  default:
    printf("Parent process\n");
    while (1);
    printf("Parent exiting\n");
    break;
  }


  return 0;
}



#endif

#if 0
//set alarm
struct sigaction new,old;
int count;
void my_function(int signum){
  printf("Gow signal : %d\n",signum);
  
}
int main(){
  signal(SIGALRM,my_function);
  alarm(5);
  printf("pid %d\n",getpid());
  while(1){
    printf("hello\n");
    sleep(1);
  }
  return 0;

  return 0;
}

#endif

#if 0
//set alarm again and again
struct sigaction new,old;
int count;
void my_function(int signum){
  printf("Gow signal : %d\n",signum);
  alarm(2);
  
}
int main(){
  signal(SIGALRM,my_function);
  alarm(5);
  printf("pid %d\n",getpid());
  while(1){
    printf("hello\n");
    sleep(1);
  }
  return 0;

  return 0;
}

#endif
#if 0
//rise function
struct sigaction new,old;
int count;
void my_function(int signum){
  printf("Gow signal : %d\n",signum);
  alarm(2);
  
}
int main(){
  signal(SIGALRM,my_function);
  alarm(5);
  printf("pid %d\n",getpid());
  sleep(3);
  raise(SIGALRM);
  sleep(2);
  return 0;
}


#endif
#if 0
//use another signal
struct sigaction new,old;
int count;
void my_function(int signum){
  printf("Gow signal : %d\n",signum);
}
int main(){
  signal(SIGALRM,my_function);
  alarm(5);
  printf("pid %d\n",getpid());
  sleep(3);
  raise(SIGUSR1);
  sleep(2);
  return 0;
}

#endif
#if 0
struct sigaction new,old;
int count;
void my_function(int signum){
  printf("Gow signal : %d\n",signum);
  alarm(2);
  
}
int main(){
  signal(SIGALRM,my_function);
  alarm(5);
  printf("pid %d\n",getpid());
  // sleep(3);
 pause();
  return 0;
}

#endif
#if 0
struct sigaction new,old;
int count;
void my_function(int signum){
  printf("Gow signal : %d\n",signum);
  alarm(2);
  
}
int main(){
  signal(SIGALRM,my_function);
  alarm(5);
  printf("pid %d\n",getpid());
  sleep(1);
  kill(getpid(),SIGALRM);
  // sleep(2);
  return 0;
}

#endif
#if 0
struct sigaction new,old;
int count;
void my_function(int signum){
  printf("Gow signal : %d\n",signum);
  printf("i came to my own function\n");
   system("date");
  // alarm(2);
  
}
int main(){
  signal(SIGALRM,my_function);
  alarm(5);
  printf("pid %d\n",getpid());
  system("date");
  int  rem = sleep(30);
  printf("rem : %d\n",rem);
  sleep(rem);
  system("date");
 printf("main terminate\n");
 return 0;
}

#endif
#if 1

struct sigaction new,old;
int count;
void my_function(int signum,siginfo_t * s,void *ptr){

  printf("Gow signal : %d\n",signum);
 
}
int main(){
  new.sa_flags = SA_RESTART; 
  new.sa_sigaction = my_function;
  printf("start\n");
  sigaction(SIGINT,&new,NULL);
  char ch;
  int i;
  i = read(0,&ch,1);
  if(i == -1){
    perror("Error ");
  }
  printf("ch : %c\n",ch);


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