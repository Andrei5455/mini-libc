// SPDX-License-Identifier: BSD-3-Clause

#include <unistd.h>
#include <internal/syscall.h>
#include <errno.h>

int truncate(const char *path, off_t length)
{
	int ret_val = syscall(__NR_truncate, path, length);
	if (ret_val < 0) {
		errno = -ret_val;
		return -1;
	}
	return 0;
}
