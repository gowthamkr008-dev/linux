#include <stdio.h>

void fun2(){
  printf("Function 2\n");
}

/*create a static library file
create object file == gcc -c *.c

create a lirary == ar rcs librarystatic.a  *.o

linkage == gcc main.c librarystatic.a 

compile normal with  ./a.out 
*/



/*

gowtham@GowthamKR:~/Linux_Internals/2-11-26$ ar rcs librarystatic.a  file1.o file2.o
ar: file1.o: No such file or directory
gowtham@GowthamKR:~/Linux_Internals/2-11-26$ ls
file2.c  file2.o  file3.c  file3.o  main.c
gowtham@GowthamKR:~/Linux_Internals/2-11-26$ ar rcs librarystatic.a  *.o
gowtham@GowthamKR:~/Linux_Internals/2-11-26$ ls
file2.c  file2.o  file3.c  file3.o  librarystatic.a  main.c
gowtham@GowthamKR:~/Linux_Internals/2-11-26$ ar -rcs librarystatic.a  *.o
gowtham@GowthamKR:~/Linux_Internals/2-11-26$ ls
file2.c  file2.o  file3.c  file3.o  librarystatic.a  main.c
gowtham@GowthamKR:~/Linux_Internals/2-11-26$ gcc main.c librarystatic.a 
gowtham@GowthamKR:~/Linux_Internals/2-11-26$ ls
a.out  file2.c  file2.o  file3.c  file3.o  librarystatic.a  main.c
gowtham@GowthamKR:~/Linux_Internals/2-11-26$ cd dynamic
bash: cd: dynamic: No such file or directory
gowtham@GowthamKR:~/Linux_Internals/2-11-26$ ls librarystatic.a  -l
-rw-r--r-- 1 gowtham gowtham 3202 Nov  2 10:50 librarystatic.a
gowtham@GowthamKR:~/Linux_Internals/2-11-26$ 





*/

