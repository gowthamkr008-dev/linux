// #include <stdio.h>
// #include <signal.h>
// #include <stdlib.h>
// #include <unistd.h>



// void my_function(int signum,siginfo_t *info,void *ptr){
//   printf("signal number %p\n",info->si_addr);
//   exit(signum);
// }


// int main(){
//   struct sigaction new;

//   new.sa_sigaction = my_function;

//   new.sa_flags = SA_SIGINFO;
  
//   sigemptyset(&new.sa_mask);
//   sigaction(SIGSEGV,&new,NULL);
//   printf("pid %d\n",getpid());
//   int *ptr = NULL;
//   *ptr = 10;


//   return 0;

// }



#include <stdio.h>
#include <signal.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>

struct sigaction new, old;

void my_function(int signum, siginfo_t *s, void *ptr)
{
    printf("Segmentation fault caused by address:%p\n", s->si_addr);
    exit(1);
}

int main()
{
    new.sa_flags = SA_SIGINFO;
    new.sa_sigaction = my_function;

    // sigemptyset(&new.sa_mask);

    sigaction(SIGSEGV, &new, &old);

    printf("PID : %d\n", getpid());

    char *p = NULL;
    strcpy(p,"gowtham");
    printf("data %s\n",p);

    return 0;
}
