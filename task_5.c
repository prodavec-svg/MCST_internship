#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <errno.h>
#include <unistd.h>
#include <string.h>


extern const char *const sys_errlist[];
extern int sys_nerr;

int main(void) {
    // Выполняем системный вызов open для несуществующего файла
    int fd = open("this_file_does_not_exist.txt", O_RDONLY);

    if (fd == -1) {
        perror("Can't open file");

        
        printf("Errno = %d\n", errno);

        //невозможно на современной ubuntu
        // if (errno > 0 && errno < sys_nerr) {
        //     printf("sys_errlist[%d]: %s\n", errno, sys_errlist[errno]);
        // } else {
        //     printf("sys_errlist: Unknown error\n");
        // }


        return errno;
    }

    // Если чудом файл открылся, закрываем его
    close(fd);
    return EXIT_SUCCESS;
}