// SPDX-License-Identifier: BSD-3-Clause

#include <unistd.h>
#include <internal/syscall.h>
#include <errno.h>
#include <sys/types.h>

int truncate(const char *path, off_t length)
{
	/* TODO: Implement truncate(). */
	int descriptor = syscall(__NR_truncate, path, length);

	if(descriptor < 0){
		errno = -descriptor;
		return -1;
	}
	return descriptor;
}
