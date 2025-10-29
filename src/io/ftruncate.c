// SPDX-License-Identifier: BSD-3-Clause

#include <unistd.h>
#include <internal/syscall.h>
#include <errno.h>
#include <sys/types.h>

int ftruncate(int fd, off_t length) //cuts or extends function
{
	/* TODO: Implement ftruncate(). */
	int descriptor = syscall(__NR_ftruncate, fd, length);

	if (descriptor < 0){
		errno = -descriptor;
		return -1;
	}
	return descriptor;
}
