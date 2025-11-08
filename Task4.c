#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>
#include <stdlib.h>
#include <string.h>

extern int errno;

int main()
{
	const char *filename = "log.txt";
	int fd;
	ssize_t nread, nwrite;
	char input[1024];
	char buf[1100];

	errno = 0;

	printf("Enter a line for log: ");
	fflush(stdout);

	nread = read(0, input, sizeof(input) - 1);
	if(nread == -1) {
		perror("reading failed");
		close(fd);
		exit(1);
	}

	input[nread] = '\0';

	if (nread > 0 && input[nread - 1] == '\n')
		input[nread - 1] = '\0';

	snprintf(buf, sizeof(buf), "PID=%d: %s\n", getpid(), input);

	fd = open(filename, O_WRONLY | O_CREAT | O_APPEND, 0644);
        if (fd == -1){
                perror("opening log file failed");
                exit(1);
        }

	nwrite = write(fd, buf, strlen(buf));
	if(nwrite == -1){
		perror("writing to log.txt failed");
		close(fd);
		exit(1);
	}

	off_t offset = lseek(fd, 0, SEEK_CUR);
	if (offset == -1){
		perror("lseek failed");
		close(fd);
		exit(1);
	}
	
	printf("Final file offset after write: %lld\n", (long long)offset);

	close(fd);
	return 0;

/*
Even though O_APPEND is used, lseek(fd, 0, SEEK_CUR) still returns a growing offset. 
This is because the file descriptor's current offset moves forward with each write, 
even if the OS ensures data is appended at the end atomically.
*/

}
