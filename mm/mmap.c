// SPDX-License-Identifier: BSD-3-Clause

#include <sys/mman.h>
#include <errno.h>
#include <internal/syscall.h>

void *mmap(void *addr, size_t length, int prot, int flags, int fd, off_t offset)
{
	void *ret_val = (void *)syscall(__NR_mmap, addr, length, prot, flags, fd, offset);
	if ((long)ret_val < 0) {
		errno = -(long)ret_val;
		return MAP_FAILED;
	}
	return ret_val;
}

void *mremap(void *old_address, size_t old_size, size_t new_size, int flags)
{
	void *ret_val = (void *)syscall(__NR_mremap, old_address, old_size, new_size, flags);
	if ((long)ret_val < 0) {
		errno = -(long)ret_val;
		return MAP_FAILED;
	}
	return ret_val;
}

int munmap(void *addr, size_t length)
{
	int ret_val = syscall(__NR_munmap, addr, length);
	if (ret_val < 0) {
		errno = -ret_val;
		return -1;
	}
	return 0;
}
