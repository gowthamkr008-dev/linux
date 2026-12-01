#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
 #include <sys/stat.h>

void copycontent(int src,int dest){
  char ch;
  while( read(src,&ch,1) >0 ){
    write(dest,&ch,1);
  }
}

int main(int argc,char *argv[])
{

  struct stat st;
  
  int ind_src = 1,ind_des = 2;
  if(argc == 4 ){
    ind_des++;
    ind_src++;
  }else if(argc < 3)
  {
    printf("invalid argument\n");
    printf("./a.out  <source filename>   <destination filename>\n");
    return -1;
  }
  
 
  printf("src %d \ndest  %d\n",ind_src,ind_des);
  int src_fd = open(argv[ind_src],O_RDONLY);
  
  if(src_fd == -1)
  {
    printf("error in src \n");
    perror("Error ");
    return -1;
  }



 
  
  int dest_fd = open(argv[ind_des],O_EXCL|O_CREAT|O_WRONLY,0644);
  
  if(dest_fd == -1)
  {
    if(errno == EEXIST)
    {
      char ch;
      printf("do you want to overwrite or not [Y/N] : ");
      // scanf("%c",&ch);
      ch = getc(stdin);
      fflush(stdin);
      if(ch == 'y' || ch == 'Y'){
      dest_fd = open(argv[ind_des],O_TRUNC|O_WRONLY);
     
      if(dest_fd == -1)
      {
        printf("error in dest file");
        return -1;
      }
    }else{
      return -1;
    }
     }else
     {
      perror("Error ");
      return -1;
     }
}

if(argc == 4 && strcmp(argv[1],"-p") == 0)
{
  fstat(src_fd,&st);
  fchmod(dest_fd,st.st_mode);
  }
    
  copycontent(src_fd,dest_fd);
  
  close(src_fd);
  close(dest_fd);

}