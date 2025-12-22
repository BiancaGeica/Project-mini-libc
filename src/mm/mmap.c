// SPDX-License-Identifier: BSD-3-Clause

#include <sys/mman.h>
#include <errno.h>
#include <internal/syscall.h>

// mmap gets memory from the operating system and malloc takes the memory and manages it
void *mmap(void *addr, size_t length, int prot, int flags, int fd, off_t offset)
{
	/* TODO: Implement mmap(). */
	long parametru = syscall(__NR_mmap, addr, length, prot, flags, fd, offset);

	if(parametru < 0){
		errno = -parametru;
		return MAP_FAILED;
	}
	return (void *)parametru; //update: added cast because function gave warning that void function returns long (*it worked before too*)
}

//memory remap -> mremap
void *mremap(void *old_address, size_t old_size, size_t new_size, int flags)
{
	/* TODO: Implement mremap(). */
    long parametru = syscall(__NR_mremap, old_address, old_size, new_size, flags);

	if(parametru < 0){
		errno = -parametru;
		return MAP_FAILED;
	}

	return (void *)parametru;
}

//munmap = frees memory the hardcore way
int munmap(void *addr, size_t length)
{
	/* TODO: Implement munmap(). */
	long alt_parametru = syscall(__NR_munmap, addr, length);

	if(alt_parametru < 0){
		errno = -alt_parametru;
		return -1;
	}
	return 0;
}
