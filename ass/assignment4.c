#include <stdio.h>
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>

int  isprime(int i){
  if (i <=1){
    return 0;
  }
  for(int j =2;j < i;j++){
    if(i % j == 0){
      return 0;
    }
  }
  return 1;

}



int main(int argc,char *argv[]){
  if(argc != 2){
    printf("invalid argument\n");
    printf("./a.out <file name>\n");
    return -1;
  }

   
  int fd = open(argv[1],O_EXCL | O_CREAT |O_WRONLY ,0666);
  if(fd == -1){
    if(errno == EEXIST){
      fd = open(argv[1],O_TRUNC|O_WRONLY);
    }else{
      perror("Error : ");
      return -1;
    }

  }
  
    int pid  = fork();
   
  switch (pid)
  {
  case -1:
  printf("fork fail\n");
  return -1;
  break; 
  case 0:{
    fflush(stdout);
    int bac = dup(STDOUT_FILENO);
    int d = dup2(fd,STDOUT_FILENO);
    struct flock lock;
    lock.l_type = F_WRLCK;
    lock.l_whence = SEEK_SET;
    lock.l_start = 0;
    lock.l_len = 0;
    lock.l_pid = getpid();
    fcntl(fd,F_SETLKW,&lock);
    for(int i =1;i<15;i++){
      if(isprime(i) == 1){
        printf("%d ",i);
      }
    }
    printf("\n");
    lock.l_type = F_UNLCK;
    fflush(stdout);
    close(d);
    dup(bac);
  }
  break;
  
  default:{
    fflush(stdout);   
    int backup = dup(STDOUT_FILENO);
    int c = dup2(fd,STDOUT_FILENO);

    struct flock lock_p;
    lock_p.l_type = F_WRLCK;
    lock_p.l_whence = SEEK_SET;
    lock_p.l_start = 0;
    lock_p.l_len = 0;
    lock_p.l_pid = getpid(); 


    fcntl(fd, F_SETLKW,&lock_p); 

    int first =0,second = 1,next;
    while ( first <= 10){
         printf("%d ",first);
        next = first + second;
        first = second;
        second = next;   
    }
    printf("\n");
    
    fflush(stdout);
    lock_p.l_type = F_UNLCK;
    dup2(backup,c);
    close(backup);
    
  }
    break;
  }
  close(fd);
  printf("done\n");
  return 0;
}      