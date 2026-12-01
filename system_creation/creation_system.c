#include <stdio.h>
#include <stdlib.h>
 #include <unistd.h>


#if 0

int main(){
  printf("Before system\n");
  system("ls");
  printf("After  system\n");
  return 0;
}
#endif



#if 0

int main(){
  printf("PID: %d\n",getpid());
  printf("PPID: %d\n",getppid());
  printf("Before system\n");
 system("./hello.out");
  printf("After  system\n");
  return 0;
}
#endif


#if 0

int main(){
  printf("before system\n");
  fork();  //statement appear ater which is appear in the make a copy
  printf("After system\n");
}
#endif


#if 1
int main(){
  printf("before system\n");
  fork(); 
  fork();
  fork();
  printf("After system\n");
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