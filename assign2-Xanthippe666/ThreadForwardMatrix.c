#ifdef KERNEL

#else
	#define KERNEL1 1
#endif


#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <assert.h>
#include <math.h>

#define _GNU_SOURCE 
#define __USE_GNU
#include <sched.h>  
#include <unistd.h>
#include <pthread.h>


#include <string.h>

#include <immintrin.h>
#include <xmmintrin.h>



#define max(a,b)(a>b?a:b)

#define min(a,b) max(b,a)

// #define BALANCE

#ifdef TEST
#define DEBUG_PRINT_ARRAY
#else
#define TIMER
#endif

#define FLOAT

#ifdef TEST
	// #define P_NUM 4
	// #define MATRIX_SIZE 16
	// #define FLOAT
#endif

#ifdef INT
#define ELEMENT_TYPE int
#define MPI_ELEMENT_TYPE MPI_INT
#endif

#ifdef FLOAT
#define ELEMENT_TYPE float
#define MPI_ELEMENT_TYPE MPI_FLOAT
#endif

#ifdef DOUBLE
#define ELEMENT_TYPE double
#define MPI_ELEMENT_TYPE MPI_DOUBLE
#endif


#define N_COLS MATRIX_SIZE
#define N_ROWS MATRIX_SIZE 
#define N MATRIX_SIZE

void printArrayRow(ELEMENT_TYPE* arr, int row){
	if (row > N_ROWS - 1){ return;}
	// printf("(%d) PRINTING - %s array\n", processor_name,name);
	for (int i = row; i < row+1; i++){
		for(int j = 0; j < N_COLS; j++){
			#ifdef FLOAT
				printf("%.2f\t",arr[i*N_COLS + j]);
			#endif
			#ifdef INT
				printf("%d\t",arr[i*N_COLS + j]);
			#endif
			#ifdef DOUBLE
				printf("%.2lf\t",arr[i*N_ROWS + j]);
			#endif
		}
		printf("\n");
	}
}

void printArray(ELEMENT_TYPE* arr, char* name, unsigned int processor_name){
	// printf("(%d) PRINTING - %s array\n", processor_name,name);
	for (int i = 0; i < N_ROWS; i++){
		for(int j = 0; j < N_COLS; j++){
			#ifdef FLOAT
				#ifdef THREADING2
					printf("%.2f\t",arr[i*(N_COLS+1) + j]);
				#else
					printf("%.2f\t",arr[i*N_COLS + j]);
				#endif
			#endif
		}
		printf("\n");
	}
}








// ///////////////////////////////PTHREAD BARRIER FROM MUTEX LOCK/////////////////
typedef int custom_pthread_barrierattr_t;
typedef struct
{
	pthread_mutex_t mutex;//lock
	pthread_cond_t  cond;//condition
	int count;
	int tripCount;
} custom_pthread_barrier_t;

int custom_pthread_barrier_init(custom_pthread_barrier_t *barrier,
	const custom_pthread_barrierattr_t* attr, 
	unsigned int count)
{
	if(count == 0){
		return -1;
	}
	if(pthread_mutex_init(&(barrier->mutex), 0) <0){
		return -1;
	}
	if(pthread_cond_init(&(barrier->cond), 0) < 0){
		pthread_mutex_destroy(&(barrier->mutex));
		return -1;
	}
	barrier->tripCount = count;
	barrier->count = 0;

	return 0;
}

int custom_pthread_barrier_destroy(custom_pthread_barrier_t* barrier){
	pthread_cond_destroy(&barrier->cond);
	pthread_mutex_destroy(&barrier->mutex);
	return 0;
}




#if P_NUM==1
	#define P_NUM_LOG 1
#elif P_NUM==2
	#define P_NUM_LOG 1
#elif P_NUM==4
	#define P_NUM_LOG 2
#elif P_NUM==8
	#define P_NUM_LOG 3
#elif P_NUM==16
	#define P_NUM_LOG 4
#elif P_NUM==32
	#define P_NUM_LOG 5
#else
	#define P_NUM_LOG 1
#endif
// #define BARRIER_1 1 //centralized barrier
// #define BARRIER_2 1 // Sense reversing barrier
// #define BARRIER_3 1 // replace mutex with CAS atomic instructions
// #define BARRIER_4 1
typedef struct
{
	int myflags[2][P_NUM_LOG];
	int* partnerflags[2][P_NUM_LOG];
} dessemination_barrier_flags;

typedef struct
{
	#ifdef BARRIER_4
		dessemination_barrier_flags* localflags;
		int parity;
	#endif

	int sense;

} barrier_payload;

// shared
dessemination_barrier_flags allnodes[P_NUM];
int global_sense = 0;

// private variables
void init_barrier_payload(barrier_payload* payload, int thread_id){
	
	// printf("init private variables\n");

		payload->sense = 1;
		#ifdef BARRIER_4
			payload->parity = 0;
			payload->localflags = &allnodes[thread_id];
		#endif
}
void init_shared_variables(){
	// printf("init shared variables\n");
	for(int i = 0; i < P_NUM; i++){
	for(int r = 0; r < 2; r++){
		int power_k = 1;
	for(int k = 0; k < P_NUM_LOG; k++){
		allnodes[i].myflags[r][k] = 0;
		int j = (i+power_k) % P_NUM;
		power_k *= 2;
		allnodes[i].partnerflags[r][k] = &allnodes[j].myflags[r][k]; //todos
	}}}


}
void custom_pthread_barrier_wait(custom_pthread_barrier_t *barrier, int thread_id, 
	barrier_payload* payload){

	int sense = payload->sense;

	#ifdef BARRIER_4

		int parity = payload->parity;
		dessemination_barrier_flags* localflags = payload->localflags;

		for(int i = 0; i < P_NUM_LOG; i++){
			*localflags->partnerflags[parity][i] = sense;
			while(localflags->myflags[parity][i] != sense){
				// printf("waiting\n");
				sleep(0.0000001);//000000001
			}
			// printf("(%d) synced with partner\n", i);
		}
		if(parity == 1){
			payload->sense = !sense;
		}
		payload->parity = 1 - parity;

	#elif BARRIER_3
		__sync_fetch_and_add(&barrier->count, 1);
		if(barrier->count == P_NUM){
			__sync_bool_compare_and_swap(&barrier->count, barrier->count, 0);
			__sync_bool_compare_and_swap(&global_sense, global_sense, !sense);
		}else{
			// float try = 1.0;
			// int count = 0;
			while(sense == global_sense){
				sleep(0.00001);//0000001
				// try*=2.0;
				// count++;
				// if(count > 1000000){break;}
			}
		}
		payload->sense = !sense;
	#elif BARRIER_2
		// printf("(%d) local: %d, global: %d\n", thread_id, sense, global_sense);
		// sleep(0.00001);
		pthread_mutex_lock(&barrier->mutex);
		(barrier->count)++;
		pthread_mutex_unlock(&(barrier->mutex));
		if(barrier->count == P_NUM){
			pthread_mutex_lock(&barrier->mutex);
			barrier->count = 0;
			global_sense = !sense;
			pthread_mutex_unlock(&(barrier->mutex));
		}else{
			float try = 1.0;
			while(sense == global_sense){
				sleep(0.000001);
				// try*=2.0;
			}
		}
		payload->sense = !sense;
	#elif BARRIER_2_NO
		__sync_fetch_and_add(&barrier->count, 1);
	if(barrier->count >= barrier->tripCount){
	// if(){
		// __sync_bool_compare_and_swap(&barrier->count, barrier->count, 0);
		__sync_bool_compare_and_swap(&barrier->count, barrier->count, 0);
		pthread_cond_broadcast(&barrier->cond);
	}else{
		pthread_cond_wait(&(barrier->cond), &(barrier->mutex));
	}
	#elif BARRIER_1
	pthread_mutex_lock(&barrier->mutex);
	(barrier->count)++;
	if(barrier->count >= barrier->tripCount){
		barrier->count = 0;
		pthread_cond_broadcast(&barrier->cond);
		pthread_mutex_unlock(&barrier->mutex);
		// return 1;
	}else{
		pthread_cond_wait(&(barrier->cond), &(barrier->mutex));
		pthread_mutex_unlock(&(barrier->mutex));
		// return 0;
	}
	#endif
}

#ifdef THREADING1
	ELEMENT_TYPE a1[N_ROWS ][N_COLS ];
	pthread_t THREAD_POOL[P_NUM];
	int THREAD_BOUNDS[P_NUM][3];
	void init(){

	}
	void post(){

	}
	void * threadfunc_1(void * arg){
			//printf("(%ld)Thread done\n", (long) arg);


			int p = (long) arg;

			int i = THREAD_BOUNDS[p][2];

			for(int j = THREAD_BOUNDS[p][0]; j < THREAD_BOUNDS[p][1]; j++){
				ELEMENT_TYPE ratio = a1[j][i] / a1[i][i];
			for(int k = i; k < N_COLS; k++){
				a1[j][k] -= ratio * a1[i][k] ;
			}}

	}


	#elif THREADING2


	// SHARED VARIABLES
	ELEMENT_TYPE a1[N_ROWS +1][N_COLS+1 ];
	pthread_t THREAD_POOL[P_NUM];
	int THREAD_IDS[P_NUM];
	pthread_barrier_t mybarrier;
	custom_pthread_barrier_t customBarrier;


	// PThread function
	int set_cpu(int i){
		cpu_set_t mask;
		CPU_ZERO(&mask);

		CPU_SET(i, &mask);

		if(-1 == pthread_setaffinity_np(pthread_self() ,sizeof(mask),&mask))  
		{  
			return -1;  
		}  

		return 0;
	}
	void init(){
		init_shared_variables();
		for(int i = 0; i < P_NUM; i++){
			// pthread_mutex_init(&THREAD_LOCKS[i], 0);
		}
	}
	void post(){
		for(int i = 0; i < P_NUM; i++){
			// pthread_mutex_destroy(&THREAD_LOCKS[i], 0);
		}
	}
	void * threadfunc_2(void * arg){


		// Other init
		int thread_id = *(int*)arg;
		set_cpu(thread_id);

		int flag = 0;
		if(thread_id == (P_NUM - 1)){
			flag = 1;
		}

		// PRIVATE VARIABLES
		barrier_payload payload;
		init_barrier_payload(&payload, thread_id);
		// int sense = 0;


		// pre-timers
		struct timespec time_start, time_finish;
		double elapsed = 0.0;
		double wait_elapsed = 0.0;
		struct timespec wait_start, wait_end;

		clock_gettime(CLOCK_MONOTONIC, &time_start);

		// start one forward elimination
		int final_end = N_ROWS - 1;//N_ROWS - 1;
		for(int i = 0; i < final_end; i++){

			#ifdef NO_BALANCE
				int BLOCK = (N_ROWS)/P_NUM;
				int start = (i+1) + thread_id * BLOCK;
				int end = start + BLOCK;
				if(end > N_ROWS){ end = N_ROWS;}
			#elif BALANCE
				int BLOCK = (N_ROWS - i - 1)/P_NUM;
				int start = (i+1) + thread_id * BLOCK;
				int end = start + BLOCK;
				if(end > N_ROWS){ end = N_ROWS;}
			#else
				int BLOCK = (N_ROWS - i - 1)/P_NUM;
				int start = (i+1) + thread_id * BLOCK;
				int end = 0.0;
				
				if(flag){ end += N_ROWS;}
				else{ end += start + BLOCK;}
			#endif

			// if(flag){ end += N_ROWS;}
			// else{ end += start + BLOCK;}

			// one round forward elimination
			for(int j = start; j < end; j++){
				ELEMENT_TYPE ratio = a1[j][i] / a1[i][i];
				a1[j][i] = 0.0;
				for(int k = i+1; k < N_COLS; k++){
					a1[j][k] -= ratio * a1[i][k] ;
				}
			}

			// printf("(%d) done\n", thread_id);
			// post timers
			clock_gettime(CLOCK_MONOTONIC, &wait_start);

			////////////////////////////////////////////////////////////////////////
			// BARRIERS
			#ifdef BARRIER_0
			pthread_barrier_wait(&mybarrier);
			#else
			// sense = custom_pthread_barrier_wait(&customBarrier, thread_id, sense);
			custom_pthread_barrier_wait(&customBarrier, thread_id, &payload);
			#endif
			////////////////////////////////////////////////////////////////////////

			clock_gettime(CLOCK_MONOTONIC, &wait_end);

			wait_elapsed += ((wait_end.tv_sec - wait_start.tv_sec)
				+ (wait_end.tv_nsec - wait_start.tv_nsec) / 1000000000.0);
		}

		clock_gettime(CLOCK_MONOTONIC, &time_finish);

		elapsed = (time_finish.tv_sec - time_start.tv_sec);
		elapsed += (time_finish.tv_nsec - time_start.tv_nsec) / 1000000000.0;

		#ifdef TIMER
			printf("(%d) %f, wait: %f\n", thread_id, elapsed, wait_elapsed);
		#endif

	}

#else
	ELEMENT_TYPE a1[N_ROWS ][N_COLS ];
	ELEMENT_TYPE pivot_row[N_COLS];
#endif


#define LOOP_N N









int main(){

	init();

	int cpu_nums = sysconf(_SC_NPROCESSORS_CONF);  
    printf("cpu_numbs = %d\n", cpu_nums);  

	unsigned int CURRENT_PIVOT = 0;

	int world_rank = P_NUM;

	for (int i = 0; i < N_ROWS; i++){
		for(int j = 0; j < N_COLS; j++){
			ELEMENT_TYPE val = (ELEMENT_TYPE) ((rand() % 200) - 100); // [-100, 100]
			
			// for testing
			#ifdef TEST
				val = (ELEMENT_TYPE) ((i*N + j+3)*(i*N + j+3) *(i*N + j+3)  % 29);
			#endif
			a1[i][j] = val;

		}
	}

	struct timespec start, finish;
	double elapsed;

	clock_gettime(CLOCK_MONOTONIC, &start);

	#ifdef THREADING1
			int odd = 1;
			// vanilla matrix forward elimination
			for(int i = 0; i < N_ROWS - 1; i++){

				int start = i+1;

				int remain = (N_ROWS - i - 1) % P_NUM;
				int BLOCK = (N_ROWS - i - 1)/P_NUM;
				for(int p = 0; p < P_NUM-1; p++){
					// row bounds, say 0 to ROW_I
					// say ROW_I+1 to ROW_I*2 ...
					THREAD_BOUNDS[p][0] = start;
					THREAD_BOUNDS[p][1] = start + BLOCK;
					THREAD_BOUNDS[p][2] = i;
					start += BLOCK;
				}
				THREAD_BOUNDS[P_NUM-1][0] = start;
				THREAD_BOUNDS[P_NUM-1][1] = N_ROWS;
				THREAD_BOUNDS[P_NUM-1][2] = i;
				for(int p = 0; p < P_NUM; p++){
					pthread_create(&THREAD_POOL[p], NULL, threadfunc_1, (void*)( (long) p));
				}
				for(int p = 0; p < P_NUM; p++){
					pthread_join(THREAD_POOL[p], NULL);
				}
			
			}
	#elif THREADING2_1
		// each processor assigned in the beginning

		pthread_barrier_init(&mybarrier, NULL, P_NUM); //THREAD_COUNT + 1 ?

		custom_pthread_barrier_init(&customBarrier, NULL, P_NUM);

		for(int p = 0; p < P_NUM; p++){
			THREAD_IDS[p] = p;
			pthread_create(&THREAD_POOL[p], NULL, threadfunc_2, &THREAD_IDS[p]);
		}


		for(int p = 0; p < P_NUM; p++){
			pthread_join(THREAD_POOL[p], NULL);
		}

  		pthread_barrier_destroy(&mybarrier);
		  
  		custom_pthread_barrier_destroy(&customBarrier);
	#elif THREADING2
		// each processor assigned in the beginning

		pthread_barrier_init(&mybarrier, NULL, P_NUM); //THREAD_COUNT + 1 ?

		custom_pthread_barrier_init(&customBarrier, NULL, P_NUM);

		for(int p = 0; p < P_NUM; p++){
			THREAD_IDS[p] = p;
			pthread_create(&THREAD_POOL[p], NULL, threadfunc_2, &THREAD_IDS[p]);
		}


		for(int p = 0; p < P_NUM; p++){
			pthread_join(THREAD_POOL[p], NULL);
		}

  		pthread_barrier_destroy(&mybarrier);
		  
  		custom_pthread_barrier_destroy(&customBarrier);
	#elif THREADING3
		// each processor assigned in the beginning

		pthread_barrier_init(&mybarrier, NULL, P_NUM); //THREAD_COUNT + 1 ?

		for(int p = 0; p < P_NUM; p++){
			THREAD_IDS[p] = p;
			pthread_create(&THREAD_POOL[p], NULL, threadfunc_3, &THREAD_IDS[p]);
		}

		for(int p = 0; p < P_NUM; p++){
			pthread_join(THREAD_POOL[p], NULL);
		}

  		pthread_barrier_destroy(&mybarrier);

	#else
			// vanilla matrix forward elimination
			for(int i = 0; i < N_ROWS - 1; i++){
			for(int j = i+1; j < N_ROWS; j++){
				ELEMENT_TYPE ratio = a1[j][i] / a1[i][i];
			for(int k = i; k < N_COLS; k++){
				a1[j][k] -= ratio * a1[i][k] ;
			}}}
	#endif


    clock_gettime(CLOCK_MONOTONIC, &finish);

	elapsed = (finish.tv_sec - start.tv_sec);
	elapsed += (finish.tv_nsec - start.tv_nsec) / 1000000000.0;

	#ifdef TIMER
		printf("%f\n", elapsed);
	#endif


	#ifdef TEST
		printArray((ELEMENT_TYPE*)a1, "a", 0);
	#endif

	
	post();

	return 0;

}


