#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>
#include <pwd.h>
#include <grp.h>
#include <time.h>

const char* get_file_type(mode_t mode) {
    if (S_ISREG(mode))  return "regular file";
    if (S_ISDIR(mode))  return "directory";
    if (S_ISCHR(mode))  return "character device";
    if (S_ISBLK(mode))  return "block device";
    if (S_ISFIFO(mode)) return "FIFO/pipe";
    if (S_ISLNK(mode))  return "symlink";
    if (S_ISSOCK(mode)) return "socket";
    return "unknown";
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Использование: %s <путь_до_файла>\n", argv[0]);
        return EXIT_FAILURE;
    }

    struct stat sb;

    if (stat(argv[1], &sb) == -1) {
        perror("stat");
        return EXIT_FAILURE;
    }

    struct passwd *pw = getpwuid(sb.st_uid);
    struct group  *gr = getgrgid(sb.st_gid);

    printf("  File: %s\n", argv[1]);
    
    printf("  Size: %-10ld\tBlocks: %-10ld IO Block: %-6ld %s\n", 
           (long)sb.st_size, (long)sb.st_blocks, (long)sb.st_blksize, get_file_type(sb.st_mode));
           
    printf("Device: %lxh/%ldd\tInode: %-10ld  Links: %ld\n", 
           (long)sb.st_dev, (long)sb.st_dev, (long)sb.st_ino, (long)sb.st_nlink);

    printf("Access: (%04o/........)  Uid: (%5d/%8s)   Gid: (%5d/%8s)\n",
           sb.st_mode & 07777, 
           sb.st_uid, pw ? pw->pw_name : "unknown",
           sb.st_gid, gr ? gr->gr_name : "unknown");

    printf("Access: %s", ctime(&sb.st_atime));
    printf("Modify: %s", ctime(&sb.st_mtime));
    printf("Change: %s", ctime(&sb.st_ctime));

    return EXIT_SUCCESS;
}