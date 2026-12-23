 #define _XOPEN_SOURCE
#include <stdio.h>
#include <unistd.h>
#include <signal.h>
#include <time.h>
#include <string.h>
#include <ctype.h>
int flag;

void my_handler(int sig_num){
  printf("ser alarm \n");
  flag = 1;
}



int main(int argc,char *argv[]){

  if(argc < 2){
    printf("Invlid argument\n");
    printf("usage ./a.out time[HH:MM:SS] date[DD/MM/YYYY]\n");
    return -1;
  }


  if(argv[1][0] < '0' ||  argv[1][0] >'2' || !isdigit(argv[1][1])  || (argv[1][0] == 2 && argv[1][1] >= '4') ||  isdigit(argv[1][2])){
    printf("Error: Invalid time\n");
    return -1;
  }



  signal(SIGALRM,my_handler);

  time_t curr_time = time(NULL);

  struct tm usr_time;
  usr_time.tm_isdst = -1;

  strptime(argv[1],"%H:%M:%S",&usr_time);

  if(argc > 2){
    // printf("date passed \n");
    strptime(argv[2],"%d/%m/%Y",&usr_time);
  }else{
    struct tm * loc_time;
   loc_time =  localtime(&curr_time);
   usr_time.tm_mday =  loc_time->tm_mday;
   usr_time.tm_mon = loc_time->tm_mon;
   usr_time.tm_year = loc_time->tm_year;
  }
  
  time_t u_time = mktime(&usr_time);


  printf("user time %ld\n curr_time %ld\n",u_time,curr_time);
  if(u_time > curr_time){
   alarm(u_time  - curr_time);
   if(argv[2] != NULL){
    printf("set alarm for %s %s",argv[1],argv[2]);
   }else{
    printf("Set alarm for %s for today \n", argv[1]);
   }
  printf("%ld",u_time - curr_time); 
  }else{
    printf("invalid time");
    return -1;
  }


  sleep(u_time - curr_time);
   
while(flag ==1){
  printf("Wake­up...Alarm..!! \n");
  int choice;
  printf("1. Snooze 2. Exit \nEnter a option: ");
  scanf("%d",&choice);
  if(choice == 1){
    time_t min;
    printf("Enter snooze time : ");
    scanf("%ld",&min);
    printf("%ld",min*60);
    alarm(min * 60);
    sleep(min *60);

  }else if(choice == 2){
    flag = 0;
  }

 }



  return 0;
}

/*

u > c
use SIGALRM

alarm(120)

curr_time;
time(&curr_time);
or 
curr_time = time(&curr_time);   current system call



tc1
a.out "set a alarm time(8 15 00)" "optional date month year"
user not pass only time set alarm in today

tc2 
a.out "alarm time" "date"
a.out 8 15 00 14 12 2026
Cla usign the 2 argument time and date "date is not a mandaitory"

./a.out 8:15:00



{


cla validation 
1 cmd pass or not
2 time pass or not
3 date pass or not


time_t curr_time = time(NULL);
      or
time_t curr_time;
time(&curr_time);



convert the string into structute format
struct tm var;   
convert time  = strptime(argv[1],"%H:%M:%S",&var);
           or 
convert time  = strptime(argv[1],"%t",&var);

if(date pass in cmd){
user pass the date in argument or not
convert date  = strptime(argv[2],"%D"&var);
}else{

struct tm * ptr  = localtime(&curr_time);

this struct ptr to  store in the var 
var.tm_mday = ptr->tm_mday;
var.tm_mon = ptr->tm_mon;
var.tm_year =ptr->tm_year;
}
convert structure into total number of seconds
time_t usr_time = mktime(&var);  //return user time  second  format



alarm(usr_time - curr_time)




}





use system call
alarm 
time
strptime
*/


/*

int flag;
int main(){
  1 register alarm signal = signal(SIGALRM,my_fun);
  2 get_curr_time time();
  3 all time usr time is greater than cur time
  4 date is pass or not
  strptime();time

  if(date pass){
  date is passed convert string into structure
  [
  strptime();date
  ]
  }else{//date not pass
  struct tm * ptr  = localtime(&curr_time);
  this struct ptr to  store in the var 
    var.tm_mday = ptr->tm_mday;
    var.tm_mon = ptr->tm_mon;
    var.tm_year =ptr->tm_year;


}



  call mktime(&var); get usr_time

  call alarm syscall(usr_time - curr_time)


while(flag == 1){
repeat until usr give exit

flag = 0;


printf("wake up alarm occur\n");

printf("do you sooze or exit ")

read from user
if (ch == s){
read time from user in minute format
usr = 5 
5 * 60; 

}else if(ch == e){
break;
}

}
}


void my_fun(int signum){

set flag

flag = 1;
}

}

*/