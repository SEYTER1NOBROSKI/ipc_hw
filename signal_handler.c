#include <stdio.h>
#include <signal.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>

void signal_handler_fun(int signum) {
	char c;
	signal(signum, SIG_IGN);

	printf("\ncatched signal %d\n", signum);
	printf("Nah bro, no exit\n"
			"Do you really want to quit? [y/n]\n");
	c = getchar();
	if (c == 'y' || c == 'Y') {
		exit(0);
	} else {
		signal(signum, signal_handler_fun);
	}
	getchar();
}

int main() {
	signal(SIGINT, signal_handler_fun);

	while (1) {
		pause();
	}

	return 0;
}