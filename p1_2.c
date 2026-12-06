#include <stdio.h>
#include <pthread.h>

#define N 4
#define M 1000000

long long counter = 0;
pthread_mutex_t mutex;

void *worker(void *arg){
	for (int i = 0; i < M; i ++){
		pthread_mutex_lock(&mutex);
		counter++;
		pthread_mutex_unlock(&mutex);
	}
	return NULL;
}

int main(void){

	pthread_t threads[N];
	if(pthread_mutex_init(&mutex, NULL) != 0){
		fprintf(stderr, "pthread_mutex_init failed\n");
		return 1;
	}

	for(int i = 0; i < N; i++){
		if(pthread_create(&threads[i], NULL, worker, NULL) != 0){
			fprintf(stderr, "pthread_create failed\n");
			return 1;
		}
	}
	for (int i = 0; i < N; i++){
		if(pthread_join(threads[i], NULL) != 0){
			fprintf(stderr, "pthread_join failed\n");
			return 1;
		}
	}
	printf("Expected: %lld\n", (long long) N*M);
	printf("Actual: %lld\n", counter);

	if (pthread_mutex_destroy(&mutex) != 0){
		fprintf(stderr, "pthread_mutex_destroy failed\n");
		return 1;
	}

	return 0;
}
