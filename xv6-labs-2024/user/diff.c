#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/fcntl.h"

#define MAXLINE 512

int readline(int fd, char *buf, int max)
{
    int n = 0;
    int r;
    int got = 0;
    char c;

    while (1) {
        r = read(fd, &c, 1);

        if (r < 0) {
            return -1;
        }

        if (r == 0) {
            break;
        }

        got = 1;

        if (c == '\n') {
            break;
        }

        if (n < max - 1) {
            buf[n++] = c;
        }
    }

    buf[n] = '\0';

    if (!got) {
        return 0;
    }

    return 1;
}

int main(int argc, char *argv[])
{
    char *file1;
    char *file2;
    int quiet = 0;
    int fd1;
    int fd2;
    int r1;
    int r2;
    int line = 1;
    int different = 0;
    char buf1[MAXLINE];
    char buf2[MAXLINE];

    if (argc == 3) {
        file1 = argv[1];
        file2 = argv[2];
    } else if (argc == 4 && strcmp(argv[1], "-q") == 0) {
        quiet = 1;
        file1 = argv[2];
        file2 = argv[3];
    } else if (argc == 4 && strcmp(argv[3], "-q") == 0) {
        quiet = 1;
        file1 = argv[1];
        file2 = argv[2];
    } else {
        printf("Usage: diff file1 file2 [-q]\n");
        exit(1);
    }

    fd1 = open(file1, O_RDONLY);
    if (fd1 < 0) {
        fprintf(2, "diff: cannot open %s\n", file1);
        exit(1);
    }

    fd2 = open(file2, O_RDONLY);
    if (fd2 < 0) {
        fprintf(2, "diff: cannot open %s\n", file2);
        close(fd1);
        exit(1);
    }

    while (1) {
        r1 = readline(fd1, buf1, MAXLINE);
        r2 = readline(fd2, buf2, MAXLINE);

        if (r1 < 0 || r2 < 0) {
            fprintf(2, "diff: read error\n");
            close(fd1);
            close(fd2);
            exit(1);
        }

        if (r1 == 0 && r2 == 0) {
            break;
        }

        if (r1 == 0 || r2 == 0 ||
            strcmp(buf1, buf2) != 0) {
            different = 1;

            if (quiet) {
                break;
            }

            if (r1 == 0) {
                printf("%s:%d: < EOF\n", file1, line);
            } else {
                printf("%s:%d: < %s\n", file1, line, buf1);
            }

            if (r2 == 0) {
                printf("%s:%d: > EOF\n", file2, line);
            } else {
                printf("%s:%d: > %s\n", file2, line, buf2);
            }
        }

        line++;
    }

    close(fd1);
    close(fd2);

    if (quiet && different) {
        printf("diff: files differ\n");
    }

    exit(0);
}
