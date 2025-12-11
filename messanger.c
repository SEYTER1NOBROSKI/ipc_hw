#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define MSG_KEY 1234

long send_type, recv_type;

/* Define the message structure */
struct mymsg {
	long mtype;		/* Message type */
	char mtext[1024];	/* Message content */
};

/* Sender process */
void sender()
{
	int msgid, ret;
	struct mymsg msg;

	/* Create or open the message queue */
	msgid = msgget(MSG_KEY, IPC_CREAT | 0666);
	if (msgid < 0) {
		perror("msgget");
		exit(1);
	}

	/* Construct the message */
	msg.mtype = send_type;
	fgets(msg.mtext, sizeof(msg.mtext), stdin);
	//deleting \n
	msg.mtext[strcspn(msg.mtext, "\n")] = 0;

	/* Send the message */
	ret = msgsnd(msgid, &msg, sizeof(struct mymsg) - sizeof(long), 0);
	if (ret < 0) {
		perror("msgsnd");
		exit(1);
	}

	printf("Sent message: %s\n", msg.mtext);
}

/* Receiver process */
void receiver()
{
	int msgid, ret;
	struct mymsg msg;

	/* Open the message queue */
	msgid = msgget(MSG_KEY, IPC_CREAT | 0666);
	if (msgid < 0) {
		perror("msgget");
		exit(1);
	}

	/* Receive the message */
	ret = msgrcv(msgid, &msg, sizeof(struct mymsg) - sizeof(long), recv_type, 0);
	if (ret < 0) {
		perror("msgrcv");
		exit(1);
	}

	printf("Received message: %s\n", msg.mtext);
}

int main(int argc, char *argv[])
{
	pid_t pid;
	int id;

	id = atoi(argv[1]);

	if (id == 1) {
		send_type = 1;
		recv_type = 2;
	} else {
		send_type = 2;
		recv_type = 1;
	}

	pid = fork();
	if (pid < 0) {
		perror("fork");
		exit(1);
	}

	if (pid == 0) {
		while(1) {
			receiver();
		}
	} else {
		while(1) {
			sender();
		}
	}

	return 0;
}