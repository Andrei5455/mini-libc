typedef long time_t;

struct timespec {
    time_t tv_sec;
    long tv_nsec;
} ;

int nanosleep(const struct timespec *rqtp, struct timespec *rmtp);
unsigned int sleep(unsigned int seconds);
