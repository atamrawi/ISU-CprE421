#include <pthread.h>
#include <stdio.h>
#include <time.h>
#include <unistd.h>

pthread_mutex_t lock1, lock2;

/* Fix 1: Global Lock Ordering — both threads ALWAYS acquire lock1 before lock2 */
void *ordered_worker(void *arg) {
    int id = *(int *)arg;
    pthread_mutex_lock(&lock1);
    printf("[Ordered Thread %d] Acquired lock1, now acquiring lock2...\n", id);
    struct timespec ts = { .tv_sec = 0, .tv_nsec = 50000000L };
    nanosleep(&ts, NULL);

    pthread_mutex_lock(&lock2);
    printf("[Ordered Thread %d] Acquired lock2 — work complete!\n", id);
    pthread_mutex_unlock(&lock2);
    pthread_mutex_unlock(&lock1);
    return NULL;
}

/* Fix 2: tryLock + backoff — break Hold-and-Wait by releasing lock2 if lock1 is busy */
void *trylock_worker(void *arg) {
    int id = *(int *)arg;
    for (;;) {
        pthread_mutex_lock(&lock2);
        if (pthread_mutex_trylock(&lock1) == 0) {
            printf("[TryLock Thread %d] Acquired lock2 + lock1 cleanly!\n", id);
            pthread_mutex_unlock(&lock1);
            pthread_mutex_unlock(&lock2);
            return NULL;
        }
        pthread_mutex_unlock(&lock2); // Release held lock before retrying
        struct timespec ts = { .tv_sec = 0, .tv_nsec = 10000000L };
        nanosleep(&ts, NULL);
    }
}

int main(void) {
    pthread_t t1, t2;
    int id1 = 1, id2 = 2;

    pthread_mutex_init(&lock1, NULL);
    pthread_mutex_init(&lock2, NULL);

    pthread_create(&t1, NULL, ordered_worker, &id1);
    pthread_create(&t2, NULL, trylock_worker, &id2);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    pthread_mutex_destroy(&lock1);
    pthread_mutex_destroy(&lock2);
    printf("All threads completed with zero deadlocks.\n");
    return 0;
}
