#include <stdio.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

static void write_sequence(char letter)
{
    unsigned i;
    const unsigned niterations = 100;

    for (i = 0; i < niterations; ++i) {
        printf("%c = %u, ", letter, i);
    }
    printf("\nIn child => Own pid : %ld\n", (long)getpid());
    printf("In child => Parent's pid : %ld\n", (long)getppid());
}

int main(void)
{
    const char letters[] = {'A', 'B', 'C'};
    pid_t child_pids[3];

    for (unsigned i = 0; i < 3; ++i) {
        child_pids[i] = fork();
        if (child_pids[i] < 0) {
            perror("fork");
            return 1;
        }
        if (child_pids[i] == 0) {
            write_sequence(letters[i]);
            return 0;
        }
    }

    for (unsigned i = 0; i < 3; ++i) {
        printf("In parent => Child %c's pid is %ld\n",
               letters[i], (long)child_pids[i]);
    }

    for (unsigned i = 0; i < 3; ++i) {
        if (waitpid(child_pids[i], NULL, 0) < 0) {
            perror("waitpid");
            return 1;
        }
    }

    return 0;
}
