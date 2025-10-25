// SPDX-License-Identifier: BSD-3-Clause

#include <fcntl.h>
#include <internal/syscall.h>
#include <stdarg.h>
#include <errno.h>

int open(const char *filename, int flags, ...)//flags: ways to tell the system how to open the file, 3-file permissions
{
	/* TODO: Implement open system call. */
    int output = syscall(__NR_open, filename, flags);

	if(output < 0){
		errno = -output;
		return -1;
	}

	return output;
}
