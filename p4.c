#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <semaphore.h>

#define N 10

sem_t semA;
sem_t semB;
sem_t semC;

typedef struct {
    char letter;
    sem_t *mine;
    sem_t *next;
} thread_arg;

void *printer(void *arg){

	thread_arg str = *(thread_arg *) arg;
	for (int i = 0; i < N; i++){
		sem_wait(str.mine); //constructed as pointer
		printf("%c %d\n", str.letter, i);
		sem_post(str.next);
	}	
	return NULL;
}

int main(){


	pthread_t threadA;
	pthread_t threadB;
	pthread_t threadC;
	sem_init(&semA, 0, 1);
	sem_init(&semB, 0, 0);
	sem_init(&semC, 0, 0);

	thread_arg a = {'A', &semA, &semB};
	thread_arg b = {'B', &semB, &semC};
	thread_arg c = {'C', &semC, &semA};

	pthread_create(&threadA, NULL, printer, &a);
	pthread_create(&threadB, NULL, printer, &b);
	pthread_create(&threadC, NULL, printer, &c);

	pthread_join(threadA, NULL);
	pthread_join(threadB, NULL);
	pthread_join(threadC, NULL);

	sem_destroy(&semA);
	sem_destroy(&semB);
	sem_destroy(&semC);
	
	return 0;
}
