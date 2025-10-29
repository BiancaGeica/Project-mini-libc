#ifndef __TIME_H__
#define __TIME_H__1

struct timespec{
    long tv_sec;
    long tv_nsec;
};

int nanosleep(const struct timespec *secunde, const struct timespec *nanosecunde);

#endif
