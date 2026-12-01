#include <stdio.h>
#include <sys/fcntl.h>
#include <errno.h>
#include <unistd.h>

void dup_(int fd){
  fflush(stdout);
  int backup = dup(STDOUT_FILENO);  // take a backup of stdout
  close(STDOUT_FILENO);              //close the file in table of 1
  int c =  dup(fd);                 //duplicate the file of fd return east positive integer is not 1 free it will return 1
  printf("write in file use dup \n");  //print write to the file 
  close(c);                         //close the file no 1 is empty
  dup(backup);                      //now duplicate a backup the std get back to normal position
  close(backup);                    //closethe backup
  printf("print in the stdout\n");  //print in the stdout or terminal
 
}


void dup_2(int fd){
  fflush(stdout);
  int backup = dup(STDOUT_FILENO);  //backup of the stdout 
  int c = dup2(fd,STDOUT_FILENO);   //close the stdout and return duplicate of the fd return least positive integer 
  printf("write  in file use dup 2\n");       //write in file 
  dup2(backup,c);                   //close the c dup the backup not stdout back to the file 1
  close(backup);                    //close the backup
  printf("write in stdout\n");     //print normal in stdout
}
int main(int argc ,char *argv[]){


  if(argc != 2){
    printf("invalid argument\n");
    printf("usage ./a.out <filename>\n");
    return -1;

  }


  int fd;
  fd = open(argv[1],O_CREAT |O_EXCL |O_WRONLY ,0666);
  if(fd ==  -1){
    if(errno == EEXIST){
      fd = open(argv[1],O_TRUNC|O_WRONLY,0666);
    }
  }

  int opt;
  printf("MENU\n1.DUP1\n2.DUP2\nEnter option : ");
  scanf("%d",&opt);
  fflush(stdin);

  switch (opt)
  {
  case 1:
  dup_(fd);
    /* code */
    break;
  case 2:
    dup_2(fd);
    break;

  default:
  printf("invalid argument \n");  
  break;
  }
  



close(fd);
return 0;
}