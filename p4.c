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

        if (sem_init(&semA, 0, 1) != 0) { perror("sem_init semA"); return 1; }
        if (sem_init(&semB, 0, 0) != 0) { perror("sem_init semB"); return 1; }
        if (sem_init(&semC, 0, 0) != 0) { perror("sem_init semC"); return 1; }

        thread_arg a = {'A', &semA, &semB};
        thread_arg b = {'B', &semB, &semC};
        thread_arg c = {'C', &semC, &semA};

        if (pthread_create(&threadA, NULL, printer, &a) != 0) { fprintf(stderr, "pthread_create A failed\n"); return 1; }
        if (pthread_create(&threadB, NULL, printer, &b) != 0) { fprintf(stderr, "pthread_create B failed\n"); return 1; }
        if (pthread_create(&threadC, NULL, printer, &c) != 0) { fprintf(stderr, "pthread_create C failed\n"); return 1; }

        if (pthread_join(threadA, NULL) != 0) { fprintf(stderr, "pthread_join A failed\n"); return 1; }
        if (pthread_join(threadB, NULL) != 0) { fprintf(stderr, "pthread_join B failed\n"); return 1; }
        if (pthread_join(threadC, NULL) != 0) { fprintf(stderr, "pthread_join C failed\n"); return 1; }

        if (sem_destroy(&semA) != 0) { perror("sem_destroy semA"); return 1; }
        if (sem_destroy(&semB) != 0) { perror("sem_destroy semB"); return 1; }
        if (sem_destroy(&semC) != 0) { perror("sem_destroy semC"); return 1; }

        return 0;
}
