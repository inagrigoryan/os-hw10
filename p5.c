#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <semaphore.h>

#define K 3
#define N 7

sem_t sem;
pthread_mutex_t mutex;
int count = 0;

void *print(void *arg){
    int id = *(int *) arg;
    sem_wait(&sem);

    pthread_mutex_lock(&mutex);
    count++;
    printf("Thread %d is printing (active = %d)\n", id, count);
    pthread_mutex_unlock(&mutex);

    usleep(500000);

    pthread_mutex_lock(&mutex);
    count--;
    pthread_mutex_unlock(&mutex);

    sem_post(&sem);

    return NULL;

}

int main(){

    pthread_t threads[N];
    int ids[N];

    if (sem_init(&sem, 0, K) != 0) { perror("sem_init"); return 1; }
    if (pthread_mutex_init(&mutex, NULL) != 0) { fprintf(stderr, "pthread_mutex_init failed\n"); return 1; }

    for(int i = 0; i < N; i++) {
        ids[i] = i+1;
        if (pthread_create(&threads[i], NULL, print, &ids[i]) != 0) {
            fprintf(stderr, "pthread_create failed\n");
            return 1;
        }
    }

    for (int i = 0; i < N; i++) {
        if (pthread_join(threads[i], NULL) != 0) {
            fprintf(stderr, "pthread_join failed\n");
            return 1;
        }
    }

    if (sem_destroy(&sem) != 0) { perror("sem_destroy"); return 1; }
    if (pthread_mutex_destroy(&mutex) != 0) { fprintf(stderr, "pthread_mutex_destroy failed\n"); return 1; }

    return 0;
}
