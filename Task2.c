#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>
#include <sys/types.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <string.h>

extern int errno;

int main()
{
    const char *filename = "data.txt";
    const char *text = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
   
    int fd;
    ssize_t nwrite;
    off_t size;
    char buf[26];

    errno = 0;

    fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd == -1) {
	    perror("opening data.txt for writing failed");
            exit(1);
    }

    nwrite = write(fd, text, strlen(text));
    if (nwrite == -1) {
	    perror("writing to data.txt failed");
            close(fd);
            exit(1);
    }

    if (close(fd) == -1){
	    perror("close failed");
    }


    fd = open(filename, O_RDWR);
    if (fd == -1) {
	    perror("reopening data.txt failed");
            exit(1);
    }

    size = lseek(fd, 0, SEEK_END);
    if (size == -1){
	    perror("lseek failed");
            close(fd);
            exit(1);
    }
    printf("Current file size: %ld bytes\n", size);

    if (ftruncate(fd, 10) == -1){
	    perror("ftruncate failed");
            close(fd);
            exit(1);
    }

    size = lseek(fd, 0, SEEK_END);
    if (size == -1) {
	    perror("lseek failed");
            close(fd);
            exit(1);
    }
    printf("File size after truncation: %ld bytes\n", size);

    if (lseek(fd, 0, SEEK_SET) == -1){
	    perror("lseek rewind failed");
            close(fd);
            exit(1);
    }

    ssize_t nread = read(fd, buf, sizeof(buf));
    if (nread == -1){
	    perror("read failed");
            close(fd);
            exit(1);
    }

    buf[nread] = '\0';
    printf("File content after truncation: %s\n", buf);

    if(close(fd) == -1) {
	    perror("close fialed");
    }

    return 0;
}



