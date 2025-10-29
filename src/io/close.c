// SPDX-License-Identifier: BSD-3-Clause

#include <unistd.h>
#include <internal/syscall.h>
#include <stdarg.h>
#include <errno.h>

int close(int fd)
{
	/* TODO: Implement close(). */
	//when it returns 0 - succesfully closed
	//errno - error number

	int output = syscall(__NR_close, fd); //3 is the syscall for close: x64.syscall.sh link from lab1

    if (output < 0){
		errno = -output; //errno could be only possitive
		return -1;
	}

	return output;
}
