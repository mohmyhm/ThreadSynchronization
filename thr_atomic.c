#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>



double sum = 0;
pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

int m;//total_range
int n;//number_of_threads



void* worker(void* arg) {
	long tid  = (long)arg;//thread index
	int start =  tid * (m/n)+1 ;
	int end =  (tid+1)*(m/n) ;

        if (tid == n - 1) {//bug
                end = m;
	}

	double lsum = 0;
	for (int i = start;i<= end; i++) {//bug
		lsum  += sqrt(sqrt(i));
	}

	printf("thread %ld lsum : %f\n", tid,lsum);

	pthread_mutex_lock(&lock);
	sum += lsum;//critical region
	pthread_mutex_unlock(&lock);

}

int main(int argc,char* argv[]) {

	n = atoi(argv[1]);
	m = atoi(argv[2]);
	pthread_t thr[n];//bug

	for (long i = 0; i<n;i++) {//bug
		pthread_create(&thr[i],NULL,worker,(void*)i);//To consider i as a Tid, i is passed to the worker function as a parameter
	}
	for (int i = 0; i<n;i++){//waiting for other threads to complete their execution
		pthread_join(thr[i],NULL);
	}

	printf("Total sum is : %f\n",sum);
}

