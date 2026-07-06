#include <unistd.h>
#include <internal/syscall.h>

int puts(const char *str) {
    int str_len = 0;
    for (int i = 0; *(str + i) != '\0'; i++)
        str_len++;
    int ret_val = (int)syscall(__NR_write, 1, str, str_len);
    if (ret_val == -1)
        return -1;
    ret_val = (int)syscall(__NR_write, 1, "\n", 1);
    if (ret_val == -1)
        return -1;
    return 0;
}
