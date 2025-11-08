#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>
#include <stdlib.h>
#include <unistd.h>

extern int errno;

int main() 

{
	int fd;
	char file[256];
	off_t file_size;
	ssize_t nread;
	char c;

	errno = 0;

	printf("Enter path to an existing text file: ");
	scanf("%255s", file);

	fd = open(file, O_RDONLY);
	if(fd == -1){
		perror("opening file failed");
		exit(1);
	}


	file_size = lseek(fd, 0, SEEK_END);
	if(file_size == -1) {
		perror("lseek failed");
		close(fd);
		exit(1);
	}

	if(file_size == 0) {
		write(1, "\n", 1);
		close(fd);
		return 0;
	}	
	
	for (off_t pos = file_size - 1; pos >= 0; pos--) 
	{
		if (lseek(fd, pos, SEEK_SET) == -1) {
			perror("lseek failed");
			close(fd);
			exit(1);
		}

		nread = read(fd, &c, 1);
		if(nread == -1) {
			perror("read failed");
			close(fd);
			exit(1);
		}

		if(write(1, &c, 1) == -1){
			perror("write failed");
			close(fd);
			exit(1);
		}
	}
	
	write(1, "\n", 1);

	close(fd);
	return 0;
}
