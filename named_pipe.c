#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>

int main(int argc, char *argv[]) 
{
	char buf[1024];
	int fd_write, fd_read;
	pid_t pid;

	if (argc < 3) {
		printf("Usage: %s <write_fifo> <read_fifo>\n", argv[0]);
		printf("Example Term 1: %s f1 f2\n", argv[0]);
		printf("Example Term 2: %s f2 f1\n", argv[0]);
		return -1;
	}

	mkfifo(argv[1], 0666);
	mkfifo(argv[2], 0666);

	pid = fork();
	if (pid < 0) {
		printf("Fork error!");
		return -1;
	} else if (pid == 0) {
		fd_write = open(argv[1], O_WRONLY);
		while (1) {
			fgets(buf, sizeof(buf), stdin);
			write(fd_write, buf, strlen(buf) + 1);
		}
		close(fd_write);
	} else {
		fd_read = open(argv[2], O_RDONLY);
		while (1) {
			memset(buf, 0, sizeof(buf));
			int bytes_read = read(fd_read, buf, sizeof(buf));
			if (bytes_read > 0) {
				buf[bytes_read] = '\0';
				printf("Received message is: %s", buf);
				fflush(stdout);
			} else {
				break;
			}
		}
		close(fd_read);
	}

	return 0;
}