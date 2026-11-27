
#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <stdlib.h>
#include <time.h>
#include <sys/wait.h>
#include <semaphore.h>
#include <fcntl.h>

#define SHMSIZE 128
#define SHM_R 0400
#define SHM_W 0200
#define BUFFER_SIZE 10

const char *semName1 = "/my_sema1";
const char *semName2 = "/my_sema2";
const char *semName3 = "/my_sema3";

int main(int argc, char **argv)
{
    struct shm_struct {
        int buffer[BUFFER_SIZE]; // FIFO-buffer med 10 platser
        unsigned count;
        unsigned in;
        unsigned out;
    };

    volatile struct shm_struct *shmp = NULL;
    char *addr = NULL;
    pid_t pid = -1;
    int var1 = 0, var2 = 0, shmid = -1;

    // Skapar delat minne
    shmid = shmget(IPC_PRIVATE, SHMSIZE,
                   IPC_CREAT | SHM_R | SHM_W);

    if (shmid == -1) {
        perror("shmget");
        return 1;
    }

    // Ansluter till det delade minnet
    shmp = (struct shm_struct *)shmat(shmid, addr, 0);

    if (shmp == (void *)-1) {
        perror("shmat");
        shmctl(shmid, IPC_RMID, NULL);
        return 1;
    }

    // Initierar bufferns variabler
    shmp->count = 0;
    shmp->in = 0;
    shmp->out = 0;

    // Semafor 1: Antalet lediga platser
    sem_t *sem_id1 = sem_open(
        semName1, O_CREAT | O_EXCL, 0600, BUFFER_SIZE);

    if (sem_id1 == SEM_FAILED) {
        perror("sem_open sem_id1");
        shmdt((const void *)shmp);
        shmctl(shmid, IPC_RMID, NULL);
        return 1;
    }

    // Semafor 2: Antalet fyllda platser
    sem_t *sem_id2 = sem_open(
        semName2, O_CREAT | O_EXCL, 0600, 0);

    if (sem_id2 == SEM_FAILED) {
        perror("sem_open sem_id2");
        sem_close(sem_id1);
        sem_unlink(semName1);
        shmdt((const void *)shmp);
        shmctl(shmid, IPC_RMID, NULL);
        return 1;
    }

    // Semafor 3: Mutex, skyddar den kritiska sektionen
    sem_t *sem_id3 = sem_open(
        semName3, O_CREAT | O_EXCL, 0600, 1);

    if (sem_id3 == SEM_FAILED) {
        perror("sem_open sem_id3");
        sem_close(sem_id1);
        sem_close(sem_id2);
        sem_unlink(semName1);
        sem_unlink(semName2);
        shmdt((const void *)shmp);
        shmctl(shmid, IPC_RMID, NULL);
        return 1;
    }

    // Skapar en barnprocess
    pid = fork();

    if (pid == -1) {
        perror("fork");

        sem_close(sem_id1);
        sem_close(sem_id2);
        sem_close(sem_id3);

        sem_unlink(semName1);
        sem_unlink(semName2);
        sem_unlink(semName3);

        shmdt((const void *)shmp);
        shmctl(shmid, IPC_RMID, NULL);

        return 1;
    }

    // Initierar slumpgeneratorn separat för varje process
    srand(time(NULL) + getpid());

    if (pid > 0) {

        // Föräldraprocessen fungerar som Producer
        unsigned min = 100000;
        unsigned max = 500000;

        while (var1 < 100) {

            var1++;

            // Väntar på en ledig plats
            sem_wait(sem_id1);

            // Låser den kritiska sektionen
            sem_wait(sem_id3);

            // Skriver till buffern
            shmp->buffer[shmp->in] = var1;

            // Flyttar skrivindex cirkulärt
            shmp->in = (shmp->in + 1) % BUFFER_SIZE;

            // Ökar antalet element i buffern
            shmp->count++;

            printf("Sending %d\n", var1);
            fflush(stdout);

            // Låser upp den kritiska sektionen
            sem_post(sem_id3);

            // Meddelar att det finns ett nytt element
            sem_post(sem_id2);

            // Slumpmässig väntetid
            usleep(min + rand() % (max - min + 1));
        }

        // Väntar tills Consumer är färdig
        waitpid(pid, NULL, 0);

        // Kopplar bort det delade minnet
        shmdt((const void *)shmp);

        // Stänger semaforerna
        sem_close(sem_id1);
        sem_close(sem_id2);
        sem_close(sem_id3);

        // Tar bort semaforernas namn
        sem_unlink(semName1);
        sem_unlink(semName2);
        sem_unlink(semName3);

        // Tar bort det delade minnet
        shmctl(shmid, IPC_RMID, NULL);

    } else {

        // Barnprocessen fungerar som Consumer
        unsigned min = 200000;
        unsigned max = 2000000;

        while (var2 < 100) {

            // Väntar tills det finns ett element
            sem_wait(sem_id2);

            // Låser den kritiska sektionen
            sem_wait(sem_id3);

            // Läser från buffern
            var2 = shmp->buffer[shmp->out];

            // Flyttar läsindex cirkulärt
            shmp->out = (shmp->out + 1) % BUFFER_SIZE;

            // Minskar antalet element i buffern
            shmp->count--;

            printf("Received %d\n", var2);
            fflush(stdout);

            // Låser upp den kritiska sektionen
            sem_post(sem_id3);

            // Meddelar att en plats har blivit ledig
            sem_post(sem_id1);

            // Slumpmässig väntetid
            usleep(min + rand() % (max - min + 1));
        }

        // Kopplar bort det delade minnet
        shmdt((const void *)shmp);

        // Stänger semaforerna
        sem_close(sem_id1);
        sem_close(sem_id2);
        sem_close(sem_id3);
    }
    return 0;
}
