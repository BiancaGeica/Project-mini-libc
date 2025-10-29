#include <internal/io.h>
#include <internal/syscall.h>
#include <internal/types.h>
#include <errno.h>
#include <stdio.h>

int puts(const char *s){
    int lungime_s = 0;
    while (*(s + lungime_s) != '\0'){
        lungime_s++;
    }

    if (write(1, s, lungime_s) < 0){
        return -1;
    }

    if (write(1, "\n", 1) < 0){
        return -1;
    }
    return 0;
}
