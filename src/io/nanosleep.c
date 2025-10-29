#include <internal/syscall.h>
#include <internal/types.h>
#include <errno.h>
#include <time.h>

int nanosleep(const struct timespec *secunde, const struct timespec *nanosecunde){
     int result = syscall(__NR_nanosleep, secunde, nanosecunde);

     if (result < 0){
        errno = -result;
        return -1;
     }

     return result;
}
