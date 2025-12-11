#include <stdio.h>
#include <signal.h>
#include <sys/types.h>
#include <unistd.h>

int main() {
	pid_t pid;
	int sig;

	sig = 15;
	pid = getpid();

	printf("PID of the process is: %d\n", pid);
	printf("BB bro\n");

	kill(pid, sig);

	return 0;
}