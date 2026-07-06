// SPDX-License-Identifier: BSD-3-Clause

#include <unistd.h>
#include <internal/syscall.h>
#include <stdarg.h>
#include <errno.h>

int close(int fd)
{
	int ret_val = syscall(__NR_close, fd);
	if (ret_val < 0) {
		errno = -ret_val;
		return -1;
	}
	return 0;
}
