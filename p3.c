#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <semaphore.h>

#define BUFFER_SIZE 8
int buffer[BUFFER_SIZE];
int in_pos = 0;
int out_pos = 0;

#define P 2
#define C 2
#define K 15


sem_t empty_slots;
sem_t full_slots;
pthread_mutex_t buffer_mutex;

void *producer(void *arg){
	int id = *(int *) arg;
	for (int i = 0; i < K; i++){
		int item = (id+1)*365+i; // for producing a random item
		sem_wait(&empty_slots);
		pthread_mutex_lock(&buffer_mutex);
		
		buffer[in_pos] = item;
		in_pos = (in_pos + 1) % BUFFER_SIZE; // circular

		printf("producer %d put item %d\n", id, item);

		pthread_mutex_unlock(&buffer_mutex);
		sem_post(&full_slots);
	}
	return NULL;
}

void *consumer(void *arg){
	int id = *(int *) arg;
	for (int i = 0; i < K; i++){
		sem_wait(&full_slots);
		pthread_mutex_lock(&buffer_mutex);
		
		int item = buffer[out_pos];
		out_pos = (out_pos + 1) % BUFFER_SIZE;
		
		printf("consumer %d took item %d\n", id, item);
		pthread_mutex_unlock(&buffer_mutex);
		sem_post(&empty_slots);
	}
	return NULL;
}


int main(){
	pthread_t prod[P], cons[C];
    	int pid[P], cid[C];

	sem_init(&empty_slots, 0, BUFFER_SIZE);
	sem_init(&full_slots, 0, 0);
	pthread_mutex_init(&buffer_mutex, NULL);

	for (int i = 0; i < P; i++){
		pid[i] = i+1;
		pthread_create(&prod[i], NULL, producer, &pid[i]);
	}

	for (int i = 0; i < C; i++){
		cid[i] = i+1;
		pthread_create(&cons[i], NULL, consumer, &cid[i]);
	}

	for (int i = 0; i < P; i++){
		pthread_join(prod[i], NULL);
	}

	for (int i = 0; i < C; i++)
		pthread_join(cons[i], NULL);

	printf("done: %d items produced and consumed.\n", P * K);
	
	sem_destroy(&empty_slots);
	sem_destroy(&full_slots);
	pthread_mutex_destroy(&buffer_mutex);

	return 0;
}

