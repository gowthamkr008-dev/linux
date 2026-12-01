#include <stdio.h>

void fun1();
void fun2();

int  main(){
  fun1();
  fun2();
  return 0;
}


#include <stdio.h>

void fun1(){
  printf("Function 1\n");
}



#include <stdio.h>

void fun2(){
  printf("Function 2\n");
}