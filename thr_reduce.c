#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

double* sum;//array for storing local sums of threads
int m; //total range
int n; //number_of_threads
pthread_t* thr;
void* worker(void* arg) {
    long tid = (long)arg;//thread index
    int start =  tid * (m/n)+1;
    int end =  (tid+1)*(m/n) ;

        if (tid == n - 1) {
                end = m;
    }


    double lsum = 0;
    for (int i = start; i <= end; i++) {
       lsum += sqrt(sqrt(i));
    }
    sum[tid] = lsum;//storing local sums for each thread in sum array

    int d; // distance  betwrrn partners
    int k = 0;//additional parameter for tracking phases
    for (d = n/2; d > 0; d >>= 1) { // distance that will be divied by two in each iteration
	if ( tid < n-d ){
		break;
	}
	int partner = tid ^ d; // calculate partner index
        k +=1;//additional parameter for tracking phases
	pthread_join(thr[partner],NULL);
	sum[tid] = sum[partner]+ sum[tid] ;
	printf("Phase %d,Distance %d, Current: %ld, Partner:%d, sum[Current]: %f, lsum[Partner]: %f\n",k, d, tid, partner,sum[tid], sum[partner]);
    }
    if (tid == n-1 ) {
	printf("Final sum is : %f\n", sum[tid]);
	}
}


int main(int argc, char* argv[]) {

    n = atoi(argv[1]);
    m = atoi(argv[2]);
    thr = (pthread_t*)malloc(n*sizeof(pthread_t));// thr is the pointer that needs to be called by worker function
    sum = (double*)malloc(n*sizeof(double));// we need a dynamic memory address of size n multiply by the size of the input to save calculated sum and go back to it at then end of each phase
	//we need to calculate the bytes size that is needed
    for (long i = 0; i < n; i++) {
        pthread_create(&thr[i], NULL, worker, (void*)i);//To consider i as a Tid, i is passed to the worker function as a parameter
    }



    pthread_exit(NULL);//
}

