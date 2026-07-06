#include <internal/syscall.h>
#include <stdlib.h>
#include <errno.h>
#include "time.h"

int nanosleep(const struct timespec *duration, struct timespec *rem) {
    int ret_val = syscall(__NR_nanosleep, duration, rem);
    if (ret_val < 0)
        return -1;
    return 0;
}
