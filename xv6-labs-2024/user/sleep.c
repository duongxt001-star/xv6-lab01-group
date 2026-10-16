
#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int main(int argc, char *argv[])
{
    int ticks;

    if (argc < 2) {
        fprintf(2, "usage: sleep ticks\n");
        exit(1);
    }

    if (argc > 2) {
        fprintf(2, "sleep: invalid input\n");
        exit(1);
    }

    if (argv[1][0] == '\0') {
    fprintf(2, "sleep: invalid ticks\n");
    exit(1);
    }

    // Kiểm tra chuỗi chỉ chứa chữ số
    for (int i = 0; argv[1][i] != '\0'; i++) {
        if (argv[1][i] < '0' || argv[1][i] > '9') {
            fprintf(2, "sleep: invalid ticks\n");
            exit(1);
        }
    }

    ticks = atoi(argv[1]);
    fprintf(1, "(nothing happens for a little while)\n");
    sleep(ticks);

    exit(0);
}
