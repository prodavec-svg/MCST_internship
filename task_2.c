#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <poll.h>

#define BUF_SIZE 1024

int main(int argc, char *argv[]){
    if (argc!=3){
        perror("Неправильные аргументы\n");
        return 1;
    }

    int fd_read = open(argv[1], O_RDONLY | O_NONBLOCK);
    if (fd_read == -1) {
        perror("Ошибка открытия FIFO для чтения");
        return 1;
    }

    int fd_write = open(argv[2], O_WRONLY);
    if (fd_write == -1) {
        perror("Ошибка открытия FIFO для записи");
        close(fd_read);
        return 1;
    }

    int flags = fcntl(fd_read, F_GETFL);
    fcntl(fd_read, F_SETFL, flags & ~O_NONBLOCK);


    struct pollfd fds[2];

    fds[0].fd = STDIN_FILENO;
    fds[0].events = POLLIN;

    fds[1].fd = fd_read;
    fds[1].events = POLLIN;

    char buf[BUF_SIZE];
    printf("Чат готов, напишите что-нибудь...\n");


    while (1) {
        if (poll(fds, 2, -1) == -1) {
            perror("Ошибка poll");
            break;
        }

        if (fds[0].revents & POLLIN) {
            ssize_t bytes = read(STDIN_FILENO, buf, sizeof(buf));
            if (bytes <= 0) break;
            
            write(fd_write, buf, bytes);
        }

        if (fds[1].revents & POLLIN) {
            ssize_t bytes = read(fd_read, buf, sizeof(buf));
            if (bytes > 0) {
                write(STDOUT_FILENO, buf, bytes);
            } else if (bytes == 0) {
                printf("\n[Собеседник покинул чат]\n");
                break;
            }
        }
    }

    close(fd_read);
    close(fd_write);

    return 0;
}