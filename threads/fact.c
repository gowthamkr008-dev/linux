#include <stdio.h>

int main()
{
    static int num;
    static unsigned long long int fact = 0;
    if(fact == 0) {
        fact =1;
       scanf("%d",&num);
   }
   if(num <= -1){
          printf("Invalid input\n");
            return -1;
      }
    if(num==0){
          printf("Factorial of the given number is %lld\n",fact);
          return 0;
    }
   fact *= num;
   num--;
    main();

 return 0;  
}
