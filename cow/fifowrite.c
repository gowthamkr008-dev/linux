#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <stdlib.h>


/*
make a 2 split terminal in 
//mkfifo -m 0666 myfifo

use this to terminal for writing and another terminal for display

any termianl run 
//mkfifo -m 0666 myfifo
//mknod -m 0666 myfifo p
any one command to create a file 

then one terminal run cmd

cat > myfifo


in other terminal 

run command "cat myfifo"

why you type somthing in 1st terminal if press enter 
it display in other terminal

*/

//mkfifo -m 0666 myfifo
//mknod -m 0666 myfifo p
#if 0


//both file create a seprate execuitable file 
// gcc fifowrite.c -o wr
int main(){
  int fd ;
  // mkfifo("fifo15",0666);
  mknod("fifo15",S_IFIFO,0);
  fd = open("fifo15",O_WRONLY);
  if(fd == -1){
    perror(" ");
    return -1;
   
  }

   printf("fd : %d\n",fd);
    write(fd,"My name is gowtham",18);
    close(fd);

    return 0;
}



#endif



#if 0

int main(){
  int d;
   int fd ;
  mkfifo("fifo15",0666);   
  // mknod("fifo15",S_IFIFO | 0666,0);
  // fd = open("fifo15",O_WRONLY);
  // if(fd == -1){
  //   perror(" ");
  //   return -1;
   
  // }

  dup2(fd,STDIN_FILENO);
  system("ls");
  //  printf("fd : %d\n",fd);
  //   write(fd,"My name is gowtham",18);
    close(fd);

    return 0;

}

#endif



#if 1


int main(){
  int d;
   int fd ;
  // mkfifo("fifo15",0666);   
  mknod("fifo15",S_IFIFO | 0666,0);
  fd = open("fifo15",O_WRONLY);
  if(fd == -1){
    perror(" ");
    return -1;
   
  }

  dup2(fd,STDOUT_FILENO);
  system("ls");
  //  printf("fd : %d\n",fd);
  //   write(fd,"My name is gowtham",18);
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



#if 1

#endif