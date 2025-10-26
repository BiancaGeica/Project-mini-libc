// SPDX-License-Identifier: BSD-3-Clause

#include <sys/mman.h>
#include <errno.h>
#include <internal/syscall.h>

// mmap ia memorie de la sistemul de operare si malloc ia memoria si o gestioneaza
void *mmap(void *addr, size_t length, int prot, int flags, int fd, off_t offset)
{
	/* TODO: Implement mmap(). */
	long parametru = syscall(__NR_mmap, addr, length, prot, flags, fd, offset);

	if(parametru < 0){
		errno = -parametru;
		return MAP_FAILED;
	}
	return (void *)parametru; //update: am pus cast ca a dat warning ca functia void intoarce long (*mergea si inainte*)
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

//munmap = elibereaza memorie hardcore way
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
