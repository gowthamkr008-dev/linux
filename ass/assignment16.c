#include<stdio.h>
#include<signal.h>
#include<sys/wait.h>
#include<unistd.h>

void my_handler(int signum, siginfo_t*info, void *data)
{
    for(int i = 0; i < 20; i++)
    {
        printf("Inside handler %d \n", signum);
        sleep(1);
    } 
}

int main()
{
   struct sigaction var = {0};

   var.sa_flags = SA_SIGINFO;
   var.sa_sigaction = my_handler;

   sigemptyset(&var.sa_mask);
   sigaddset(&var.sa_mask,SIGINT);
   sigaddset(&var.sa_mask,SIGUSR1);
   sigaddset(&var.sa_mask,SIGUSR2);
   

   printf("Process %d waiting for signal, please press CTRL + c\n", getpid());
   sigaction(SIGINT, &var, NULL);
   sigaction(SIGUSR1,&var,NULL);
   sigaction(SIGUSR2,&var,NULL);
//    alarm(2);
  while(1)
   pause();


}