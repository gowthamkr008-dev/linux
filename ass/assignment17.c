#include<stdio.h>
#include<signal.h>
#include<sys/wait.h>
#include<unistd.h>

// void signal_handler(int sig_num){
//   if(sig_num == SIGCHLD){
//    int status;
//     waitpid();
//     printf("%d",WEXITED(status));

//   }
// }

// int main(){

//   signal(SIGCHLD,signal_handler);


//   int pid = fork();
//   if(pid ==0){
//     sleep(5);
//   }else if(pid < 0){
//     printf("fork fail\n");
//     return -1;
//   }else {
//     sleep(15);
//   }




//   return 0;
// }


void my_function(int signum, siginfo_t*info, void *data){
  printf("child exit status %d\n",info->si_status);
}

int main(){
  struct sigaction var;

  var.sa_flags = SA_SIGINFO | SA_NOCLDWAIT;
  var.sa_sigaction = my_function;

  sigaction(SIGCHLD,&var,NULL);


  int pid = fork();
  if(pid == 0){
    sleep(5);
  }else if(pid < 0){
    printf("fork fail\n");
    return -1;
  }else if(pid > 0){
    int ret = sleep(15);
  }


  return 0;
}