#include <stdio.h>
#include <time.h>
#include <sys/time.h>

#if 0
int main(){
  
  time_t sec;
  // date is 1970 january 1  12:00  thet time calculate the until today 
  sec = time(NULL);  //date +%s get second 
  if(sec == -1){
    return -1;
  }
  printf("sec : %ld\n",sec); 
return 0;
}

/* 
date +%s 

date +%m = month
date +%M = minute
date +%h = movth
date +%H = hour
date +%p = am or pm
*/
#endif

#if 0
int main()
{
  time_t sec1,sec2;
  // date is 1970 january 1  12:00  thet time calculate the until today 
  sec1 = time(&sec2);  //date +%s get second 
  if(sec1 == -1){
    return -1;
  }
  printf("sec : %ld\n",sec1); 
  printf("sec %ld\n",sec2);
return 0;



}
#endif

#if 0

int main(){
  struct timeval tv;
  int status;
 status =  gettimeofday(&tv,NULL);
 if(status == -1){
  return -1;
 }
 printf("sec : %ld\n",tv.tv_sec);
  printf("micro sec : %ld\n",tv.tv_usec);




}

#endif

#if 1
int main(){
  time_t sec;
  sec = time(NULL);
  char *str;
  str = ctime(&sec);
  printf("%s\n",str);

  struct tm *t;
  t = localtime(&sec);


  printf("sec : %d\n",t->tm_sec);
  printf("min : %d\n",t->tm_hour);
  printf("hour : %d\n",t->tm_min);
  printf("mday : %d\n",t->tm_mday);
  printf("wday : %d\n",t->tm_wday);
  printf("mon : %d\n",t->tm_mon);
  printf("year : %d\n",t->tm_year);
  printf("yday : %d\n",t->tm_yday);
  printf("time zone : %s\n",t->tm_zone);
  // printf("%d\n",t->tm_sec);
  // printf("%d\n",t->tm_sec);
  // printf("%d\n",t->tm_sec);
  

  str = asctime(t);
  printf("%s\n",str);

  return 0;
}
  // int         tm_sec;    // Seconds          [0, 60] 
          //  int         tm_min;    // Minutes          [0, 59] 
          //  int         tm_hour;   // Hour             [0, 23]
          //  int         tm_mday;   // Day of the month [1, 31] 
          //  int         tm_mon;    // Month            [0, 11]  (January = 0) 
          //  int         tm_year;   // Year minus 1900 */
          //  int         tm_wday;   // Day of the week  [0, 6]   (Sunday = 0) 
          //  int         tm_yday;   // Day of the year  [0, 365] (Jan/01 = 0) 
          //  int         tm_isdst;  //Daylight savings flag 

          //  long        tm_gmtoff;  //Seconds East of UTC 
            // const char * tm_zone;    Timezone abbreviation 
      //  };

#endif