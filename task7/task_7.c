#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>

void print_file(const char *filename, const char *prefix) {
    int fd = open(filename, O_RDONLY);
    if (fd == -1) {
        perror("Ошибка открытия файла для вывода");
        return;
    }
    
    printf("%s:\n", prefix);
    
    char buf[1024];
    ssize_t bytes;
    while ((bytes = read(fd, buf, sizeof(buf))) > 0) {
        write(STDOUT_FILENO, buf, bytes);
    }
    printf("\n");
    
    close(fd);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Использование: %s <путь_до_файла>\n", argv[0]);
        return EXIT_FAILURE;
    }

    int fd_in = open(argv[1], O_RDONLY);
    if (fd_in == -1) {
        perror("Ошибка открытия входного файла");
        return EXIT_FAILURE;
    }

    pid_t pid = fork();

    if (pid < 0) {
        perror("fork не удался");
        close(fd_in);
        return EXIT_FAILURE;
    }

    if (pid == 0) {
        int fd_out = open("child_copy", O_WRONLY | O_CREAT | O_TRUNC, 0644);
        if (fd_out == -1) {
            perror("Ошибка создания child_copy");
            exit(EXIT_FAILURE);
        }

        char buf[1024];
        ssize_t bytes;
        while ((bytes = read(fd_in, buf, sizeof(buf))) > 0) {
            write(fd_out, buf, bytes);
        }
        close(fd_out);

        print_file("child_copy", "Child");

        close(fd_in);
        exit(EXIT_SUCCESS);
        
    } else {
        wait(NULL);

        lseek(fd_in, 0, SEEK_SET);

        int fd_out = open("parent_copy", O_WRONLY | O_CREAT | O_TRUNC, 0644);
        if (fd_out == -1) {
            perror("Ошибка создания parent_copy");
            close(fd_in);
            return EXIT_FAILURE;
        }

        char buf[1024];
        ssize_t bytes;
        while ((bytes = read(fd_in, buf, sizeof(buf))) > 0) {
            write(fd_out, buf, bytes);
        }
        close(fd_out);

        print_file("parent_copy", "Parent");

        close(fd_in);
    }

    return EXIT_SUCCESS;
}