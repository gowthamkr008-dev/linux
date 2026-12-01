#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>


#if 0
int main(){
  printf("before system \n");
  /*passing the file path */
  // execl("/usr/bin/ls","ls", "-l",NULL); //use to give a file path
  /*when new process is start should not return the old process until any error appera*/
  /*pass the file name*/
  execlp("ls","ls","-l",NULL);            //relative path of executable
  printf("after system\n");
}
#endif

#if 0

int main(){
  char *arg[] = {"clear",NULL};
  printf("before sysqtem \n");
  execv("/usr/bin/clear",arg);
  printf("after system\n");
}



#endif


#if 0
int main(){
 
  printf("PID : %d\n",getpid());
  printf("PPID : %d\n",getppid());
  printf("before system \n");
  // system("./print.out");    //create a new process id 
  execlp("./print.out","./print.out",NULL); //use parent process pid and ppid 
  printf("after system\n");
}



#endif

#if 1
/*both fork and execp */

// use fork to continue the the parent process execlp to do the give process at a time multiple process use a fork and execp

int main(){
  printf("PID : %d\n",getpid());
  printf("PPID ; %d\n",getppid());
  int pid;
  pid = fork();

  switch(pid){
    case -1:
    return -1;
   
    case 0:
    printf("cld PID : %d\n",getpid());
    printf("cld PPID : %d\n",getppid());
    execlp("./print.out","./print.out",NULL);
    return 5;

    default :
    wait(NULL);
    printf("after system\n");
  }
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