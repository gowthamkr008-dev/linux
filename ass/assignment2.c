#include <stdio.h>
#include <fcntl.h>    //system call open
// #include <string.h>
#include <unistd.h>  //getopt function 



extern int optind;
int l_flag ,c_flag,w_flag;
void print(int line_count,int word_count,int char_count,int flag){
  printf("  ");
  if(flag == 1){
    if(l_flag == 1){
      printf("%5d ",line_count);
    }
    if(w_flag == 1){
      printf("%5d ",word_count);
    }
    if(c_flag == 1){
      printf("%5d ",char_count);
    }
  }else{
    printf("%d  %d  %d  ",line_count,word_count,char_count);
  }

}


void word_count(int fd,int *l_c,int * w_c,int *c_c){
  char ch,bch =' ';
  *l_c = *w_c = *c_c =0;
  while( read(fd,&ch,1) > 0 ){
    if(ch == '\n'){
      (*l_c)++;
    }
    if(  (ch == ' ' || ch == '\n') && (bch != ' ' && bch != '\n') ){
      (*w_c)++;
    }
    bch = ch;
    (*c_c)++;
  }

if(bch != ' ' && bch != '\n'){
  (*w_c)++;
}


}

int main(int argc,char *argv[]){
  int line_c,char_c,word_c;
  if(argc == 1){
    //======read in stdin======
    word_count(STDIN_FILENO,&line_c,&word_c,&char_c);
    print(line_c,word_c,char_c,0);
    printf("\n");
  }else{
    //=====user give option or files
    char ch;
    while( (ch = getopt(argc,argv,"lwc")) > 0){
      switch (ch)
      {
      case 'l':
      l_flag = 1;
        break;
        case 'w':
        w_flag =1;
        break;
        case 'c':
        c_flag =1;
        break;
      }
    }

    if(l_flag == 0 && c_flag == 0 && w_flag == 0){
      l_flag = 1;
      w_flag = 1;
      c_flag = 1;
    }

    if(argv[optind] == NULL){
      word_count(STDIN_FILENO,&line_c,&word_c,&char_c);
      print(line_c,word_c,char_c,1);
      printf("\n");
    }

    int total_l = 0,total_w = 0,total_c = 0,fcount = 0;

    while(argv[optind] != NULL){
      int fd = open(argv[optind],O_RDONLY);
      if(fd == -1){
        perror("Error : ");
        optind++;
      }else{
        word_count(fd,&line_c,&word_c,&char_c);
        total_c += char_c;
        total_l += line_c;
        total_w += word_c;
        print(line_c,word_c,char_c,1);
        printf(" %s\n",argv[optind]);
        optind++;
        fcount++;
        close(fd);
      }
    }
    if(fcount >= 2){
     print(total_l,total_w,total_c,1);
     printf(" Total\n");
    }

  }



  return 0;
}