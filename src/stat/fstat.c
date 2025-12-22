// SPDX-License-Identifier: BSD-3-Clause

#include <sys/stat.h>
#include <internal/syscall.h>
#include <errno.h>

int fstat(int fd, struct stat *st) //file status - gives informations about the file
{
	/* TODO: Implement fstat(). */
	int descriptor = syscall(__NR_fstat, fd, st);

	if(descriptor < 0){
		errno = -descriptor;
		return -1;
	}

	return descriptor;
}
