#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <stdlib.h>
#include <time.h>
#define SHMSIZE 128
#define SHM_R 0400
#define SHM_W 0200

int main(int argc, char **argv)
{
	struct shm_struct {
		int buffer[10]; // från 1 ändras till 10
		// FIFO
	
		unsigned count;
		unsigned in;
		unsigned out;
	};
	volatile struct shm_struct *shmp = NULL;
	char *addr = NULL;
	pid_t pid = -1;
	int var1 = 0, var2 = 0, shmid = -1;
	struct shmid_ds *shm_buf;

	/* allocate a chunk of shared memory */
	shmid = shmget(IPC_PRIVATE, SHMSIZE, IPC_CREAT | SHM_R | SHM_W);
	shmp = (struct shm_struct *) shmat(shmid, addr, 0);
	shmp->count = 0;
	shmp->in = 0;
	shmp->out = 0;

	pid = fork();
	srand(time(NULL) + getpid()); // hämtar aktuel tid
	if (pid != 0) {
		/* here's the parent, acting as producer */
		unsigned min = 100000;
		unsigned max = 500000;
		while (var1 < 100) {
			/* write to shmem */
			var1++;
			while (shmp->count == 9); /* busy wait until the buffer is empty */
			printf("Sending %d\n", var1); fflush(stdout);
			shmp->buffer[shmp->in] = var1;
			shmp->in = (shmp->in + 1) % 10;

			shmp->count++; // antalet tal i buffer ökar med 1
			min + rand() % (max - min + 1);// Slumpmässig väntetid för buffer
		}
		shmdt(addr);
		shmctl(shmid, IPC_RMID, shm_buf);
	} else {
		/* here's the child, acting as consumer */
		unsigned min = 100000;
		unsigned max = 500000;
		while (var2 < 100) {
			/* read from shmem */
			while (shmp->count == 0); /* busy wait until there is something */
			
			var2 = shmp->buffer[shmp->out];
			shmp->out = (shmp->out + 1) % 10;
			shmp->count--; // atalet tal för custumer misnakr med 1
			printf("Received %d\n", var2); fflush(stdout);
			min + rand() % (max - min + 1);// Slumpmässig väntetid för customer

		}
		shmdt(addr);
		shmctl(shmid, IPC_RMID, shm_buf);
	}
}
