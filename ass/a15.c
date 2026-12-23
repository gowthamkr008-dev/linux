make one global variable for flag to execute code
command line validation is time pass or not
if not printf invalid command exit the program;
register the signal SIGALRM
get the current time time();
user time is greater than the current time 

struct tm var;
use the function get string into time strptime(argv[10],"%t",&var);
if(date passed){
  strptime(argv[2],"%D",&var)date
}else{
  struct tm *ptr = local time(&curr_time 5th line variable)
  var.tm_mday = ptr->tm-mday;
  var.tm_mon = ptr->tm_mon;
  var.tm_year = ptr->tm_year;
}

use this mktim() to convert time into the second format 
time_t usr_time = mktime(&var);


set alarm
alarm(usr_time - curr_time);

while(flag ==1){
  repeat until the ser enter the exit option
  reser flag to 0;
  print wake alarm occur

  ask user do yo want snoose or exit 
  read from user 
  user enter snoooze

  again ask user enter time in minute format 
  user gives 5
  set alarm 5*60 sec


  user enter exit break the loop 
}


void my_handler(int signum){
  flag =1;
}

