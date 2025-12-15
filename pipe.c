#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>

int main() 
{
	char buf[1024];
	int fd[2];
	pid_t pid;

	if (pipe(fd) == -1) {
		printf("Error with pipe!");
		return -1;
	}

	pid = fork();
	if (pid < 0) {
		printf("Fork error!");
		return -1;
	} else if (pid == 0) {
		close(fd[0]);
		while (1) {
			fgets(buf, sizeof(buf), stdin);
			write(fd[1], buf, strlen(buf) + 1);
		}
		close(fd[1]);
	} else {
		close(fd[1]);
		while (1) {
			memset(buf, 0, sizeof(buf));
			int bytes_read = read(fd[0], buf, sizeof(buf));
			if (bytes_read > 0) {
				buf[bytes_read] = '\0';
				printf("Received message is: %s", buf);
				fflush(stdout);
			} else {
				break;
			}
		}
		close(fd[0]);
	}

	return 0;
}