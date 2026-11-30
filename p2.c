#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

#ifndef USE_SPIN
#define USE_SPIN 0      // 0 = mutex, 1 = spinlock
#endif
#ifndef LONG_CS
#define LONG_CS 0       // 0 = short CS, 1 = long CS (usleep inside lock)
#endif


#define DEPOSITORS  2
#define WITHDRAWERS 2


#if LONG_CS
#define ITERS 1000      // fewer iterations, each one holds the lock ~100us, Claude's suggestion //
#else
#define ITERS 1000000
#endif

long long balance = 0;

#if USE_SPIN
pthread_spinlock_t lock;
#define LOCK()   pthread_spin_lock(&lock)
#define UNLOCK() pthread_spin_unlock(&lock)
#else
pthread_mutex_t lock;
#define LOCK()   pthread_mutex_lock(&lock)
#define UNLOCK() pthread_mutex_unlock(&lock)
#endif

void *deposit(void *arg) {
	for (int i = 0; i < ITERS; i++) {
		LOCK();
		balance++;
#if LONG_CS
		usleep(100);
#endif
		UNLOCK();
	}
	return NULL;
}

void *withdraw (void *arg){

	for (int i = 0; i < ITERS; i++) {
		LOCK();
		balance--;
#if LONG_CS
		usleep(100);
#endif
		UNLOCK();
	}

	return NULL;
}


int main(){

	pthread_t d[DEPOSITORS], w[WITHDRAWERS];
	
#if USE_SPIN
	pthread_spin_init(&lock, PTHREAD_PROCESS_PRIVATE);
#else
	pthread_mutex_init(&lock, NULL);
#endif

	for (int i = 0; i < DEPOSITORS; i++)
		pthread_create(&d[i], NULL, deposit, NULL);
	for (int i = 0; i < WITHDRAWERS; i++)
		pthread_create(&w[i], NULL, withdraw, NULL);

	for (int i = 0; i < DEPOSITORS; i++)
        	pthread_join(d[i], NULL);
	for (int i = 0; i < WITHDRAWERS; i++)
        	pthread_join(w[i], NULL);

	printf("final balance: %lld\n", balance);
#if USE_SPIN
	pthread_spin_destroy(&lock);
#else
	pthread_mutex_destroy(&lock);
#endif
    return 0;
}



