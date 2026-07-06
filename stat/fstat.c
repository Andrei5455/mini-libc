// SPDX-License-Identifier: BSD-3-Clause

#include <sys/stat.h>
#include <internal/syscall.h>
#include <errno.h>

int fstat(int fd, struct stat *st)
{
	int ret_val = syscall(__NR_fstat, fd, st);
	if (ret_val < 0) {
		errno = -ret_val;
		return -1;
	}
	return 0;
}
