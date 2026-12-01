#include <stdio.h>
#include <unistd.h>

#if 0
int main()
{
  write(1,"hello world\n",12);
  
  return 0;
}

/*  
three file is there
file descriptor

standin   =   0   use read inside the read function
standout  =   1    use write inside write function 
stderr    =   2     use write inside write function 
*/

#endif

#if 1

int main()
{
  // to avoid the system call use there is buffer


  // printf("hello");  internaly  use the printf also use the write function

  
  write(1,"hello world\n",12);    //system call
  while(1);
  
  return 0;
}


#endif

/*
file related fun    system calls
fopen              use open
fclose             use close
fseek              lseek
fread              read
fwrite             write
fscanf             read
fprintf            write
fgetc    
fputc



*/


