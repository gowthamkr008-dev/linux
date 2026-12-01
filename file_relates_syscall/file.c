#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>

// man 2 open

#if 0

int main()
{
  int fd;
  fd = open("file.c",O_RDONLY);

  // on success smallest positive value  3 will given return the open
printf("FD : %d\n",fd);
  if(fd == -1){
    perror("ERROR: ");
    return -1;
  }

  close(fd);
  return 1;
}

#endif

#if 0
// only retir not overite or delete a  previouse data

int main(){
  int fd;
  fd = open("test.txt",O_WRONLY);
  printf("FD : %d\n",fd);
  if(fd == -1){
    perror("Error : ");
    return -1;
  }
  close(fd);
  return 0;
}

#endif

#if 0

//only for create but not gave a permision
int main(){
  int fd;
  fd = open("test.txt",O_CREAT |O_WRONLY);
  printf("FD : %d\n",fd);
  if(fd == -1){
    perror("Error : ");
    return -1;
  }
  close(fd);
  return 0;
}

#endif

#if 0
int main()
{
  int fd;
  fd = open("test.txt",O_CREAT |O_WRONLY,0666);
  printf("FD : %d\n",fd);
  if(fd == -1){
    perror("Error : ");
    return -1;
  }
  close(fd);
  return 0;
}

#endif

#if 0
int main()
{
  int fd;
  /*
  o_excl  SUCCESS whenever file not there it create the file
          FAILURE the file already there file exit mes print  
  
  */

  /*
  0666 read ,write,execute
  0777 read,write,
  0444 read


  */



  fd = open("test11.txt",O_CREAT |  O_EXCL|  O_WRONLY ,0666);
  printf("FD : %d\n",fd);
  if(fd == -1){
    perror("Error : ");
    return -1;
  }
  close(fd);
  return 0;
}
#endif

#if 0


int  main(){
  int fd;
  printf("error no : %d\n",errno);
  fd = open("test.txt",O_CREAT |O_EXCL | O_WRONLY,0666);
  if(fd == -1){
  if(errno == EEXIST){
      printf("Alerady present just open\n");
      fd = open("test.txt",O_WRONLY,0666);
      printf("FD : %d\n",fd);

    } 
  }
  close(fd);
  return 0;

  }
#endif

#if 0

/*
"o_trunc" earse the old file data 

*/
int  main(){
  int fd;
  fd = open("test.txt",O_CREAT |  O_TRUNC | O_WRONLY,0666);
  if(fd == -1){
    perror("ERRor : "); 
  }
  close(fd);
  return 0;

  }
#endif

#if 0
//read data display on screen

int  main(){
  int fd;
  fd = open("test.txt",O_CREAT | O_RDONLY);
  if(fd == -1){
    perror("ERRor : "); 
  }


  char ch;
  while(read(fd,&ch,1) > 0 ){
    write(1,&ch,1);
        // wherw need to write,ch ,number of byte

  }


  close(fd);
  return 0;

  }
#endif

#if 0

int  main(){
  int fd;
  fd = open("test.txt",O_CREAT | O_RDONLY);
  if(fd == -1){
    perror("ERRor : "); 
  }
  char ch[10];
  int nbyte;
  // read return number of byte succesfully read 
  while(  (nbyte = read(fd,ch,10)) > 0 ){
    write(1,ch,nbyte);
        // wherw need to write,ch ,number of byte
  }
  close(fd);
  return 0;

  }
#endif

#if 0

int  main(){
  int fd;//file descriptor
  fd = open("test.txt",O_CREAT | O_RDONLY);
  if(fd == -1){
    perror("ERRor : "); 
  }
  char ch[10];
  int nbyte;
  // read return number of byte succesfully read 
  while(  (nbyte = read(fd,ch,10)) > 0 ){
    write(1,ch,nbyte);
        // wherw need to write,ch ,number of byte
        if(nbyte != 10){
          break;
        }
  }
  printf("\n%d\n",nbyte);
  close(fd);
  return 0;

  }

#endif

#if 0
// copy file
int main()
{
  int fd1; // file descriptor
  int fd2;
  fd2 = open("copy.txt", O_CREAT | O_EXCL | O_WRONLY, 0666);
  if (fd2 == -1)
  {
    if (errno == EEXIST)
    {
      printf("File already there\n");
      fd2 = open("copy.txt", O_WRONLY, 0666);
    }
  }
  fd1 = open("test.txt", O_CREAT | O_RDONLY);

  if (fd1 == -1)
  {
    perror("ERRor : ");
  }
  char ch[10];
  int nbyte;
  // read return number of byte succesfully read
  while ((nbyte = read(fd1, ch, 10)) > 0)
  {
    write(fd2, ch, nbyte);
    // wherw need to write,ch ,number of byte
    if (nbyte != 10)
    {
      break;
    }
  }
  printf("Done\n");
  // printf("\n%d\n",nbyte);
  close(fd1);
  close(fd2);
  return 0;
}

#endif

#if 0
int main()
{
  int fd1; // file descriptor
  int fd2;

  // when use the append mode add only the write mode also
  fd2 = open("copy.txt",O_WRONLY | O_APPEND );
      // printf("File already there\n");
      // fd2 = open("copy.txt", O_WRONLY, 0666);
  fd1 = open("test.txt",  O_RDONLY);

  if (fd1 == -1 || fd2 == -1)
  {
    perror("ERRor : ");
  }
  char ch[10];
  int nbyte;
  // read return number of byte succesfully read
  while ((nbyte = read(fd1, ch, 10)) > 0)
  {
    write(fd2, ch, nbyte);
    // wherw need to write,ch ,number of byte
    if (nbyte != 10)
    {
      break;
    }
  }
  printf("Done\n");
  // printf("\n%d\n",nbyte);
  close(fd1);
  close(fd2);
  return 0;
}


#endif

#if 0

int main()
{
  int fd;
  printf("Iam comming to the screen\n");
  int backup;
  backup = dup(1); //create a duplicate file descriptor for given file descriptor
  // dup return minimum available postitve integer

  close(1);//close  the stdout


  // open return the minimum positive integer now return 1 because it close the stdout
  fd = open("test.txt",  O_CREAT | O_WRONLY,0666);

  if (fd == -1)
  {
    perror("ERRor : ");
    return -1;
  }

  printf("I am going to the file\n");  //this msg going to the file because use the write 1
  close(fd); //close the file now free the 1
  dup(backup);  //again call the dup of backup is return the minimum value
  printf("Again want to go screen\n");
  return 0;
}



#endif

#if 0

// do the samething with changes
// internal use the dup system call
        // ls > new.txt 



#endif

#if 1
//one file descriptor happen any changes if change seen on the other file descriptor
int main()
{
  int fd;
  printf("Iam comming to the screen\n");
  int backup;
  backup = dup(1); //create a duplicate file descriptor for given file descriptor
  // dup return minimum available postitve integer

  close(1);//close  the stdout


  // open return the minimum positive integer now return 1 because it close the stdout
  fd = open("test.txt",  O_CREAT | O_WRONLY,0666);

  if (fd == -1)
  {
    perror("ERRor : ");
    return -1;
  }

  printf("I am going to the file\n");  //this msg going to the file because use the write 1
 dup2(backup,fd); // = close + dup 
//  whatever number can give like dup2(backup,2)
// if file is open close the file and dup
 //close the fd and dup2 return whatever a number we return if already open close the file and return the value  
  printf("Again want to go screen\n");
  return 0;
}


#endif


#if 1

int main()
{
  int fd;
  printf("Iam comming to the screen\n");
  int backup;


  // open return the minimum positive integer now return 1 because it close the stdout
  fd = open("test.txt",  O_CREAT |O_WRONLY,0666);

  if (fd == -1)
  {
    perror("ERRor : ");
    return -1;
  }
  backup = dup(fd);
  write(fd,"Hello ",6);
  write(backup,"world ",6);
  close(fd);
  close(backup);
//  printf("Again want to go screen\n");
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