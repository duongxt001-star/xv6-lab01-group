#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/fcntl.h"
#include "user/user.h"

#define BUFSZ 512

int main(int argc, char *argv[]) {
    int fsrc, fdst, n;
    char buf[BUFSZ];
    struct stat st_src, st_dst;

    if(argc != 3) {
        fprintf(2, "usage: cp src dst\n");
        exit(1);
    }

    fsrc = open(argv[1], O_RDONLY);
    if(fsrc < 0) {
        fprintf(2, "cp: cannot open %s\n", argv[1]);
        exit(1);
    }

    if(stat(argv[2], &st_dst) == 0 && fstat(fsrc, &st_src) == 0){
        if(st_src.dev == st_dst.dev && st_src.ino == st_dst.ino){
        fprintf(2, "cp: %s and %s are the same file\n", argv[1], argv[2]);
        close(fsrc);
        exit(1);
        }
    }

    fdst = open(argv[2], O_WRONLY | O_CREATE | O_TRUNC);
    if(fdst < 0){
        fprintf(2, "cp: cannot open %s\n", argv[2]);
        close(fsrc);
        exit(1);
    }

    while((n = read(fsrc, buf, sizeof(buf))) > 0){
        if(write(fdst, buf, n) != n){
            fprintf(2, "cp: write error\n");
            close(fsrc);
            close(fdst);
            exit(1);
        }
    }

    if(n < 0){
        fprintf(2, "cp: read error\n");
        close(fsrc);
        close(fdst);
        exit(1);
    }

    close(fsrc);
    close(fdst);
    exit(0);
}