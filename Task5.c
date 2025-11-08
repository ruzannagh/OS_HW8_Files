#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>
#include <unistd.h>
#include <string.h>
#include <stdlib.h>

extern int errno;

int main()
{
	const char *start = "START";
	const char *end = "END";
	const char *file = "sparse.bin";
	int fd;
	ssize_t nwrite;
	off_t file_size;

	errno = 0;

	fd = open(file, O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if(fd == -1){
		perror("open failed");
		exit(1);
	}

	nwrite = write(fd, start, strlen(start));
	if(nwrite == -1){
		perror("write failed");
		close(fd);
		exit(1);
	}

	if (lseek(fd, 1024 * 1024, SEEK_CUR) == -1){
		perror("lseek failed");
		close(fd);
		exit(1);	
	}

	nwrite = write(fd, end, strlen(end));
	if(nwrite == -1) {
		perror("write failed");
		close(fd);
		exit(1);
	}

	if (close(fd) == -1){
		perror("close failed");
		exit(1);
	}

	fd = open(file, O_RDONLY);
	if(fd == -1){
		perror("reopening failed");
		exit(1);
	}

	file_size = lseek(fd, 0, SEEK_END);
	if(file_size == -1){
		perror("lseek failed");
		close(fd);
		exit(1);
	}

	printf("Apparent file size: %ld bytes\n", file_size);

	if (close(fd) == -1){
                perror("close failed");
                exit(1);
        }

	return 0;

/*
Even though the file appears to be larger than 1 MB, the actual disk space used (checkable via 'du -h sparse.bin') is much smaller. 
This is because the 1 MB gap created with lseek() does not write any data — it only moves the file pointer forward.
Filesystems like ext4 or XFS mark these skipped regions as "holes."
They occupy no real disk blocks until actual data is written.
Such files are called "sparse files," meaning their apparent size (reported by ls -l) is larger than their real disk usage.
*/

}
