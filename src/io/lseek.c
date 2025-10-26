// SPDX-License-Identifier: BSD-3-Clause

#include <unistd.h>
#include <internal/syscall.h>
#include <errno.h>
#include <sys/types.h>

//off t: offset type

off_t lseek(int fd, off_t offset, int whence) //lseek = bookmark, offset = how far, wwhence = FROM where
{
	/* TODO: Implement lseek(). */
    off_t descriptor = syscall(__NR_lseek, fd, offset, whence);

	if(descriptor < 0){
		errno = -descriptor;
		return -1;
	}

	return descriptor;
}
