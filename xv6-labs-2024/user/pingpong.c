#include "kernel/types.h" 
#include "user/user.h" 
int main() { 
    int ping[2]; // ping[0,1] = đọc(nhận) , ghi(gửi) ( cha -> con)
    int pong[2]; // pong[0,1] = đọc , ghi (con -> cha)
    char buffer;
    // Tạo pipe 
    pipe(ping); 
    pipe(pong);
    // Mảng lưu 2 file descriptors 
    // Tạo tiến trình con 
    if (fork() == 0) { 
        // Tiến trình con 
        close(ping[1]);
        close(pong[0]);
         
        read(ping[0], &buffer, 1); 
        printf("%d: received ping\n", getpid()); 

        write(pong[1],"x",1);

        close(ping[0]);
        close(pong[1]);
    } 
    else { 
        // Tiến trình cha 
        close(ping[0]);   // Đóng đầu đọc ping vì ping chỉ ghi ở tiến trình cha
        close(pong[1]);   // Đóng đầu ghi pong vì pong chỉ đọc ở tiến trình cha

        write(ping[1], "x", 1);
        
        read(pong[0], &buffer ,1);
        printf("%d: received pong\n", getpid()); 

        close(ping[1]);
        close(pong[0]);
        wait(0);

        exit(0);
    }

    exit(1); 
} 