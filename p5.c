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

    sem_init(&sem, 0, K);
    pthread_mutex_init(&mutex, NULL);
    pthread_t threads[N];
    int ids[N];
    for(int i = 0; i < N; i++) {
        ids[i] = i+1;
        pthread_create(&threads[i], NULL, print, &ids[i]);
    }

    for (int i = 0; i < N; i++)
        pthread_join(threads[i], NULL);

    sem_destroy(&sem);
    pthread_mutex_destroy(&mutex);
    
    
    return 0;
}