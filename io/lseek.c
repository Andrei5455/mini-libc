// SPDX-License-Identifier: BSD-3-Clause

#include <unistd.h>
#include <internal/syscall.h>
#include <errno.h>

off_t lseek(int fd, off_t offset, int whence)
{
	int ret_val = syscall(__NR_lseek, fd, offset, whence);
	if (ret_val < 0) {
		errno = -ret_val;
		return -1;
	}
	return ret_val;
}
