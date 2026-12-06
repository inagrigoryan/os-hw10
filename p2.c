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
#define ITERS 1000      // fewer iterations, each one holds the lock ~100us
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
	if (pthread_spin_init(&lock, PTHREAD_PROCESS_PRIVATE) != 0) {
                fprintf(stderr, "pthread_spin_init failed\n");
                return 1;
        }
#else
	if (pthread_mutex_init(&lock, NULL) != 0) {
                fprintf(stderr, "pthread_mutex_init failed\n");
                return 1;
        }
#endif


        for (int i = 0; i < DEPOSITORS; i++) {
                if (pthread_create(&d[i], NULL, deposit, NULL) != 0) {
                        fprintf(stderr, "pthread_create (deposit) failed\n");
                        return 1;
                }
        }
        for (int i = 0; i < WITHDRAWERS; i++) {
                if (pthread_create(&w[i], NULL, withdraw, NULL) != 0) {
                        fprintf(stderr, "pthread_create (withdraw) failed\n");
                        return 1;
                }
        }

        for (int i = 0; i < DEPOSITORS; i++) {
                if (pthread_join(d[i], NULL) != 0) {
                        fprintf(stderr, "pthread_join (deposit) failed\n");
                        return 1;
                }
        }
        for (int i = 0; i < WITHDRAWERS; i++) {
                if (pthread_join(w[i], NULL) != 0) {
                        fprintf(stderr, "pthread_join (withdraw) failed\n");
                        return 1;
                }
        }
			
	printf("final balance: %lld\n", balance);
#if USE_SPIN
        if (pthread_spin_destroy(&lock) != 0) {
                fprintf(stderr, "pthread_spin_destroy failed\n");
                return 1;
        }
#else
        if (pthread_mutex_destroy(&lock) != 0) {
                fprintf(stderr, "pthread_mutex_destroy failed\n");
                return 1;
        }
#endif
    return 0;
}



