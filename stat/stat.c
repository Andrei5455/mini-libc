// SPDX-License-Identifier: BSD-3-Clause

#include <sys/stat.h>
#include <internal/syscall.h>
#include <fcntl.h>
#include <errno.h>

int stat(const char *restrict path, struct stat *restrict buf)
{
	int ret_val = syscall(__NR_stat, path, buf);
	if (ret_val < 0) {
		errno = -ret_val;
		return -1;
	}
	return 0;
}
