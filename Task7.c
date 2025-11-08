#include <stdio.h> 
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <errno.h>
#include <stdlib.h>

#define BUF_SIZE 1024

extern int errno;

int main()
{
	int fd1, fd2;
	char path1[256], path2[256];
	ssize_t nread1, nread2;
	unsigned char buf1[BUF_SIZE], buf2[BUF_SIZE];
	off_t byte_index = 0;

	printf("Enter first file path: ");
    	fflush(stdout);
	nread1 = read(0, path1, sizeof(path1) - 1);
    	if (nread1 == -1) {
        	perror("read path1 failed");
	        exit(1);
   	}
	if (path1[nread1 - 1] == '\n') 
		path1[nread1 - 1] = '\0';
	else 
		path1[nread1] = '\0';

	fd1 = open(path1, O_RDONLY);
        if (fd1 == -1) {
                perror("open file1 failed");
                exit(1);
        }


	printf("Enter second file path: ");
	fflush(stdout);
	nread2 = read(0, path2, sizeof(path2) - 1);
	if (nread2 == -1) {
                perror("read path2 failed");
                exit(1);
        }
	if (path2[nread2 - 1] == '\n') 
                path2[nread2 - 1] = '\0';
        else
                path2[nread2] = '\0';

	fd2 = open(path2, O_RDONLY);
	if (fd2 == -1) {
                perror("open file2 failed");
		close(fd1);
                exit(1);
        }


	while (1) 
	{
        	nread1 = read(fd1, buf1, BUF_SIZE);
		if (nread1 == -1) { 		
			perror("read file1 failed");
            		break;
		}

		nread2 = read(fd2, buf2, BUF_SIZE);
		if (nread2  == -1) {
                        perror("read file2 failed");
                        break;
                }

		if (nread1 == 0 && nread2 == 0) {
	                printf("Files are identical\n");
            		break;
		}

		ssize_t min_read = (nread1 < nread2) ? nread1 : nread2;
		for (ssize_t i = 0; i < min_read; i++) {
			if (buf1[i] != buf2[i]) {
				printf("Files differ at byte %ld\n", (long)(byte_index + i));
                		close(fd1);
		                close(fd2);
                		exit(1);
			}
		}


		if (nread1 == 0 || nread2 == 0) {
            		printf("Files differ at byte %ld\n", (long)(byte_index + min_read));
            		close(fd1);
            		close(fd2);
  			break;
		}

		byte_index += min_read;
	}

	close(fd1);
	close(fd2);
	return 0;
}
