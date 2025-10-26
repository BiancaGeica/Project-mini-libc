#include <internal/syscall.h>
#include <internal/types.h>
#include <errno.h>
#include <time.h>
//#include <internal/unistd.h>
//#include <time.h>

unsigned int sleep(unsigned int secunde){

     /*struct timespec{
      long tv_sec; //tv = time value
      long tv_nsec;
     } timp_necesar, timp_ramas;*/

     struct timespec timp_necesar, timp_ramas;

     timp_necesar.tv_sec = secunde;
     timp_necesar.tv_nsec = 0; 

     //int data = syscall(__NR_nanosleep, &timp_necesar, &timp_ramas);
     int data = nanosleep(&timp_necesar, &timp_ramas);

     if(data < 0){
        errno = -data;
        return timp_ramas.tv_sec;
     }

     return 0;
}