#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>
#include <sys/types.h>
#include <stdlib.h>

extern int errno;

int main() 
{
	int fd_src;
	int fd_dest;
	char src_path[256];
	char dest_path[256];
	char buf[1024];
	ssize_t nread, nwrite;
	ssize_t bytes_count = 0;

	errno = 0;

	printf("Write source file path: ");
	scanf("%255s", src_path);
	
	printf("Write destination file path: ");
	scanf("%255s", dest_path);

	fd_src = open(src_path, O_RDONLY);
	if (fd_src == -1) {
		perror("Opeing source file failed");
		exit(1);
	}

	fd_dest = open(dest_path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
        if (fd_dest == -1) {
                perror("Opeing destination file failed");
                close(fd_src);
		exit(1);
        }

	while ((nread = read(fd_src, buf, sizeof(buf))) > 0) 
	{
		nwrite = write(fd_dest, buf, nread);
		if (nwrite == -1) {
			perror("writing to destinatio file failed");
        		close(fd_src);
            		close(fd_dest);
           	 	exit(1);
		}
		bytes_count += nwrite;
	}

	if(nread == -1) {
		perror("reading from source failed");
	}

	printf("Total bytes copied: %ld\n", bytes_count);

	if (close(fd_src) == -1)
        	perror("close source failed");

    	if (close(fd_dest) == -1)
        	perror("close destination failed");

    	return 0;
}
