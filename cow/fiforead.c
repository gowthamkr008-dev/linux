#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <fcntl.h>
  #include <sys/stat.h>
//mkfifo -m 0666 myfifo
//mknod -m 0666 myfifo p

#if 0

int main(){
  int fd ;
  fd = open("fifo15",O_RDONLY);
  if(fd == -1){
    perror("ERROR ");
    return -1;
    
  }
  printf("fd : %d\n",fd);
    char str[50];
    read(fd,str,20);
  
    printf("data : %s\n",str);
    close(fd);

    return 0;
}
#endif


#if 1

//create a execuitable file 
// gcc fiforead.c -o rd

int main(){
  int fd ;
  fd = open("fifo15",O_RDONLY);
  if(fd == -1){
    perror("ERROR ");
    return -1;
   }
  dup2(fd,STDIN_FILENO);

  // printf("fd : %d\n",fd);
    // char str[50];
    system("wc");
    // read(fd,str,20);
  
    // printf("data : %s\n",str);
    close(fd);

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
