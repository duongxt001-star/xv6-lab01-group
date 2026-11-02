#include "kernel/types.h" 
#include "user/user.h" 
void prime_function(int) __attribute__((noreturn));

void prime_function(int fd) {
    int prime;
    if(read(fd, &prime, sizeof(int)) == 0) {
        close(fd);
        exit(0);
    }
    printf("prime %d\n", prime);
    
    int fd_next[2];
    pipe(fd_next);
    
    if(fork() == 0) {
        close(fd_next[1]);
        close(fd);
        prime_function(fd_next[0]);
    } else {
        close(fd_next[0]);
        int num;
        while(read(fd, &num, sizeof(int)) > 0) {
            if(num % prime != 0) {
                write(fd_next[1], &num, sizeof(int));
            }
        }
        close(fd);
        close(fd_next[1]);
        wait(0);
        exit(0);
    }
}
int main() { 
    int fd[2]; //fd[0] là đầu đọc(nhận)
                //fd[1] là đầu ghi(gửi)
    pipe(fd);
    if (fork() == 0) { 
        close(fd[1]);
        prime_function(fd[0]);
    } 
    else { 
        close(fd[0]);
        for(int i = 2; i <= 280; i++) {
            write(fd[1], &i, sizeof(int));
        }
        close(fd[1]);
        wait(0);
    }
    
    
    exit(0); 
} 