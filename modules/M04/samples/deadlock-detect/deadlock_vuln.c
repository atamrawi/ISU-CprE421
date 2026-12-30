#include <pthread.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

pthread_mutex_t lock1, lock2;

void *thread1_func(void *arg) {
    (void)arg;
    pthread_mutex_lock(&lock1);
    printf("Thread 1: Acquired lock1, waiting for lock2...\n");
    fflush(stdout);
    sleep(1);

    pthread_mutex_lock(&lock2);
    printf("Thread 1: Acquired lock2!\n");
    pthread_mutex_unlock(&lock2);
    pthread_mutex_unlock(&lock1);
    return NULL;
}

void *thread2_func(void *arg) {
    (void)arg;
    pthread_mutex_lock(&lock2);
    printf("Thread 2: Acquired lock2, waiting for lock1...\n");
    fflush(stdout);
    sleep(1);

    pthread_mutex_lock(&lock1);
    printf("Thread 2: Acquired lock1!\n");
    pthread_mutex_unlock(&lock1);
    pthread_mutex_unlock(&lock2);
    return NULL;
}

int main(int argc, char **argv) {
    int check_order_only = (argc > 1 && strcmp(argv[1], "--check-order") == 0);
    if (argc > 1 && strcmp(argv[1], "--watchdog") == 0) {
        alarm(3); /* Safety timer if running concurrent deadlock interactively */
    }

    pthread_t thread1, thread2;
    pthread_mutex_init(&lock1, NULL);
    pthread_mutex_init(&lock2, NULL);

    if (check_order_only) {
        /* Sequential run: no actual hang, yet TSan STILL catches lock-order inversion! */
        pthread_create(&thread1, NULL, thread1_func, NULL);
        pthread_join(thread1, NULL);
        pthread_create(&thread2, NULL, thread2_func, NULL);
        pthread_join(thread2, NULL);
    } else {
        pthread_create(&thread1, NULL, thread1_func, NULL);
        pthread_create(&thread2, NULL, thread2_func, NULL);
        pthread_join(thread1, NULL);
        pthread_join(thread2, NULL);
    }

    pthread_mutex_destroy(&lock1);
    pthread_mutex_destroy(&lock2);
    printf("Program completed.\n");
    return 0;
}
