#include <internal/syscall.h>
#include <errno.h>
#include "time.h"

unsigned int sleep(unsigned int seconds) {
    struct timespec t1, t2;
    t1.tv_sec = seconds;
    t1.tv_nsec = 0;
    int ret_val = nanosleep(&t1, &t2);
    if (ret_val < 0 && errno == EINTR)
        return (unsigned int)t2.tv_sec;
    return 0;
}
