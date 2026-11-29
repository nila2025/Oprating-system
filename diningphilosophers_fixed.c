#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>
#define NUM_PHILOSOPHERS 5
pthread_mutex_t chopsticks[NUM_PHILOSOPHERS];

const char *names[NUM_PHILOSOPHERS] = {
    "Tanenbaum",
    "Bos",
    "Lamport",
    "Stallings",
    "Silberschatz"
};

void* philosopher(void* params) {
    int id = *(int*)params;

    int left = id;
    int right = (id + 1) % NUM_PHILOSOPHERS;

    unsigned int seed = (unsigned int)time(NULL) + id;
    int first = left; // Här Ätpinne som tas först 
    int second = right; // Här  Ätpinne som tas sist

    if (id == 4) {
        first = right;
        second = left;
    }

    int thinkTime = 1 + rand_r(&seed) % 5;

    printf("%s is thinking for %d seconds.\n", names[id], thinkTime);

    sleep(thinkTime );

    printf("%s is trying to take chopstick %d.\n", names[id], first);
    pthread_mutex_lock(&chopsticks[first]); //Här
    printf("%s has taken chopstick %d.\n", names[id], first);

    int waitTime = 2 + rand_r(&seed) % 7;

    printf("%s is thinking for %d seconds while holding chopstick %d.\n", names[id], waitTime, first);

    sleep(waitTime);

    printf("%s is trying to take the chopstick %d.\n", names[id], second);
    pthread_mutex_lock(&chopsticks[second]); //Här
    printf("%s has taken chopstick %d.\n", names[id], second);

    int eatTime = 5 + rand_r(&seed) % 6;
    printf("%s is eating for %d seconds.\n", names[id], eatTime);
    sleep(eatTime);

    pthread_mutex_unlock(&chopsticks[second]);
    pthread_mutex_unlock(&chopsticks[first]);
    printf("%s has put down both chopsticks.\n", names[id]);
    return NULL;
}

int main() {
    pthread_t threads[NUM_PHILOSOPHERS];
    int ids[NUM_PHILOSOPHERS];

    for (int i = 0; i < NUM_PHILOSOPHERS; i++) {
        pthread_mutex_init(&chopsticks[i], NULL);
    } //Loopen går igenom alla fem ätpinnar och förbereder deras mutexlås.
     
    for (int i = 0; i < NUM_PHILOSOPHERS; i++) {
    ids[i] = i;
    pthread_create(&threads[i], NULL, philosopher, &ids[i]);
    } // Denna loop ger varje filsofi eget ID

    for (int i = 0; i < NUM_PHILOSOPHERS; i++) {
    pthread_join(threads[i], NULL);
    
    } // Här huvudtråden väntar tills alla fem filsofer är färdiga.

    for (int i = 0; i < NUM_PHILOSOPHERS; i++) {
    pthread_mutex_destroy(&chopsticks[i]);
    }
    return 0;
}


