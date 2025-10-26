// SPDX-License-Identifier: BSD-3-Clause

#include <internal/io.h>
#include <internal/syscall.h>
#include <internal/types.h>
#include <errno.h>

ssize_t write(int fd, const void *buf, size_t len)
{
	int numar_verificare = syscall(__NR_write, fd, buf, len);

	if (numar_verificare < 0) {
		errno = -numar_verificare;
		return -1;
	}

	return numar_verificare;
}

ssize_t read(int fd, void *buf, size_t len)
{
	int numar_verificare =  syscall(__NR_read, fd, buf, len);

	if (numar_verificare < 0) {
		errno = -numar_verificare;
		return -1;
	}

	return numar_verificare;
}
