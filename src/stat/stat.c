// SPDX-License-Identifier: BSD-3-Clause

#include <sys/stat.h>
#include <internal/syscall.h>
#include <fcntl.h>
#include <errno.h>

int stat(const char *restrict path, struct stat *restrict buf)
{
	/* TODO: Implement stat(). */
	int descriptor = syscall(__NR_stat, path, buf);

	if(descriptor < 0){
		errno = -descriptor;
		return -1;
	}
	return descriptor;
}
