#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>

#if 0
/* it take 5 sec to complete*/
int main(){
  int pid,i;
  pid = fork();
  switch (pid)
  {
  case -1:
    printf("error \n");
    return -1;

  case 0:
    printf("child process\n");
    for(i =0;i<5;i++){
      printf("child : %d\n",i);
      sleep(1);
    }
    printf("child done\n");
    break;
  default:
      printf("parent process\n");
    for(i =0;i<5;i++){
      printf("parent : %d\n",i);
      sleep(1);
    } 
    printf("parent done\n");
    
  }
}

#endif



#if 0
/* it take 5 sec to complete but the child process is done then start the parent process durig the sleep that time entire child process is done */
int main(){
  int pid,i;
  pid = fork();
  switch (pid)
  {
  case -1:
    printf("error \n");
    return -1;

  case 0:
    printf("child process\n");
    for(i =0;i<5;i++){
      printf("child : %d\n",i);
      // sleep(1);
    }
    printf("child done\n");
    break;
  default:
      printf("parent process\n");
    for(i =0;i<5;i++){
      printf("parent : %d\n",i);
      sleep(1);
    } 
    printf("parent done\n");
    
  }
}

#endif




#if 0
/* normally process run in the foreground when parent process is terminate child process will run in the background difficul to stop the process */
/* it take 5 sec to complete but in before the child done parent is done */
int main(){
  int pid,i;
  pid = fork();
  switch (pid)
  {
  case -1:
    printf("error \n");
    return -1;

  case 0:
    printf("child process\n");
    for(i =0;i<5;i++){
      printf("child : %d\n",i);
      sleep(1);
    }
    printf("child done\n");
    break;
  default:
      printf("parent process\n");
    for(i =0;i<5;i++){
      printf("parent : %d\n",i);
      // sleep(1);
    } 
    printf("parent done\n");
    
  }
}

#endif


/*wait example */
/*
parent process the block the process

wait return pid of the terminated child 
*/

#if 0
/*wait */
int main(){
  int pid,i,status,ret;
  pid = fork();
  switch (pid)
  {
  case -1:
    printf("error \n");
    return -1;

  case 0:
    printf("child process : %d\n",getpid());
    sleep(15);
    printf("child done\n");
    return 0;


  default:
  do{
    // whohang flag use should not block the parent process return until 0 

     ret =  waitpid(pid,&status,WNOHANG);
     printf("child still running \n");
     printf("ret : %d \n",ret);
     sleep(1);
  }while(ret == 0);
    printf("ret : %d\n",ret);
    printf("parent done\n");
    
  }
}

#endif


#if 1
//normal termination

int main(){
  int pid,status,res,pc;
  pid = fork();
  switch (pid)
  {
  case -1:
  printf("error\n");
  return -1;
    
  case 0:
   printf("child process\n");
    printf("child process %d\n",pid);
    res = 1/ 0;
    printf("PID child %d\n",getpid());
    printf("PPID child %d\n",getppid());
    printf("child done\n");
    // sleep(10);
    return 12;
    break;
  default:

     pc = wait(&status);
     if(WIFEXITED(status) )
     {
      printf("normal termination");
      printf("status : %d\n",WIFEXITED(status));
    }
   
  }
}


#endif



#if 0
/*normal termination */
int main(){
  int pid,i,status,ret;
  pid = fork();
  switch (pid)
  {
  case -1:
    printf("error \n");
    return -1;

  case 0:
    printf("child process : %d\n",getpid());
    sleep(15);
    printf("child done\n");
    return 0;


  default:
  do{
    // whohang flag use should not block the parent process return until 0 

    /*
    whohang flag is used to child process will be completed but parent process process has not been blocked

    */
     ret =  waitpid(pid,&status,WNOHANG);
     printf("child still running \n");
     printf("ret : %d \n",ret);
     sleep(1);
  }while(ret == 0);
   if(WIFEXITED(status) )
     {
      printf("normal termination");
      printf("status : %d\n",WIFEXITED(status));
    }
    printf("parent done\n");
  }
}

#endif

#if 1


#endif



#if 1


#endif



#if 1


#endif