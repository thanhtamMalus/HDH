#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/time.h>
#include <sys/mman.h>
#include <fcntl.h>

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Thieu tham so\n");
        exit(1);
    }

    // 1. Tạo vùng nhớ chia sẻ trước khi fork()
    const char *name = "/time_shm";
    int fd = shm_open(name, O_CREAT | O_RDWR, 0666);
    ftruncate(fd, sizeof(struct timeval));
    struct timeval *start = mmap(0, sizeof(struct timeval), PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);

    pid_t pid = fork();

    if (pid < 0) {
        fprintf(stderr, "fork tao khong thanh cong\n");
        exit(1);
    } 
    else if (pid == 0) {
        // 2. Tiến trình con ghi mốc thời gian vào vùng nhớ chung
        gettimeofday(start, NULL);

        // Dùng execvp để chạy được cả lệnh có tham số (vd: ./time ls -la)
        execvp(argv[1], &argv[1]);
        perror("Loi thuc thi lenh");
        exit(1);
    } 
    else {
        wait(NULL);

        // 3. Tiến trình cha lấy mốc end và đọc start từ vùng nhớ chung
        struct timeval end;
        gettimeofday(&end, NULL);

        double time = (end.tv_sec - start->tv_sec) + (end.tv_usec - start->tv_usec) / 1000000.0;
        fprintf(stderr, "Thoi gian: %f giay\n", time);

        // 4. Giải phóng vùng nhớ chia sẻ
        munmap(start, sizeof(struct timeval));
        close(fd);
        shm_unlink(name);
    }

    return 0;
}