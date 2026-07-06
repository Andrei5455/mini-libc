// SPDX-License-Identifier: BSD-3-Clause

#include <fcntl.h>
#include <internal/syscall.h>
#include <stdarg.h>
#include <errno.h>

int open(const char *filename, int flags, ...)
{
	int ret_val = syscall(__NR_open, filename, flags);
	if (ret_val < 0) {
		errno = -ret_val;
		return -1;
	}
	return ret_val;
}
