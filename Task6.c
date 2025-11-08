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
	const char *file = "numbers.txt";
	const char *new_line = "100\n";
	int fd;
	ssize_t nwrite, nread;
	char line[10];
	off_t offset = 0;
	char c;
        int line_count = 1;
        
	off_t start_of_line4;
        off_t end_of_line4;
        char buf[1024];
        size_t total_read = 0;

	errno = 0;

	fd = open(file, O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if(fd == -1) {
		perror("open failed");
		exit(1);
	}

	for(int i = 0; i < 10; ++i)
	{
		snprintf(line, sizeof(line), "%d\n", i + 1);
		nwrite = write(fd, line, strlen(line));
		if(nwrite == -1){
			perror("write failed");
			close(fd);
			exit(1);
		}
	}

	if (close(fd) == -1){
		perror("close failed");
		exit(1);
	}
 
	fd = open(file, O_RDWR);
	if(fd == -1){
		perror("open for update failed");
		exit(1);
	}

	while ((nread = read(fd, &c, 1)) > 0)
	{
		if (line_count == 4){
			offset = lseek(fd, -1, SEEK_CUR);
			break;
		}
		if(c == '\n') {
			line_count++;
		}
	}

	if(nread == -1) {
		perror("read failed");
		close(fd);
		exit(1);
	}

	if (line_count < 4){
		fprintf(stderr, "File has fewer than 4 lines.\n");
		close(fd);
		exit(1);
	}

	start_of_line4 = offset;
	char tmp[10];
	lseek(fd, start_of_line4, SEEK_SET);
	int idx = 0;
	while (read(fd, &c, 1) == 1){
		idx++;
		if(c == '\n')
			break;
	}
	end_of_line4 = start_of_line4 + idx;

	lseek(fd, end_of_line4, SEEK_SET);
	while ((nread = read(fd, buf + total_read, sizeof(buf) - total_read)) > 0){
		total_read += nread;
	}

	if(nread == -1){
		perror("read failed");
		close(fd);
		exit(1);
	}

	lseek(fd, start_of_line4, SEEK_SET);
	nwrite = write(fd, new_line, strlen(new_line));
	if (nwrite == -1){
		perror("write failed");
		close(fd);
		exit(1);
	}

	if (total_read > 0)
    	{
        	nwrite = write(fd, buf, total_read);
	        if (nwrite == -1){
			perror("write failed");
        	        close(fd);
                	exit(1);
		}
	}


	if(close(fd) == -1){
                perror("close failed");
		exit(1);
	}


	printf("Final file content:\n");
	fd = open(file, O_RDONLY);
	if(fd == -1) {
                perror("open failed");
                exit(1);
        }

	while ((nread = read(fd, buf, sizeof(buf))) > 0){
		write(1, buf, nread);
	}

	if(close(fd) == -1)
		perror("close failed");

 	return 0;
}
