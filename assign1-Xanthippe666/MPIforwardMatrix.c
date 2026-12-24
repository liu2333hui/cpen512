#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <assert.h>



#include <string.h>

#include <immintrin.h>
#include <xmmintrin.h>

#include <mpi.h>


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

#ifdef FLOAT
#define ELEMENT_TYPE float
#define MPI_ELEMENT_TYPE MPI_FLOAT
#endif

#define N_COLS MATRIX_SIZE
#define N_ROWS MATRIX_SIZE / P_NUM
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


#ifdef MPI1
ELEMENT_TYPE a1[MATRIX_SIZE / P_NUM ][MATRIX_SIZE ];
ELEMENT_TYPE pivot_row[N_COLS];
#elif MPI2
ELEMENT_TYPE a1[MATRIX_SIZE / P_NUM ][MATRIX_SIZE ];
ELEMENT_TYPE pivot_row[N_COLS];
#elif MPI3
ELEMENT_TYPE a1[MATRIX_SIZE / P_NUM ][MATRIX_SIZE ];
ELEMENT_TYPE pivot_row[N_COLS];
#elif MPI4
#define S 32
#define R 32
ELEMENT_TYPE a1[N_ROWS][N_COLS ];
ELEMENT_TYPE pivot_row[N_COLS];

int LOOKUP_NEXT_P[P_NUM];
int LOOKUP_PREV_P[P_NUM];

#else
ELEMENT_TYPE a1[N_ROWS ][N_COLS ];
ELEMENT_TYPE pivot_row[N_COLS];
#endif


#define LOOP_N N

int main(){

	#if (MPI4) 
		for(int p = 0; p < P_NUM; p++){
			LOOKUP_NEXT_P[p] = ((p + 1) % P_NUM);
			LOOKUP_PREV_P[p] = ((p - 1) % P_NUM);
		}
	#endif

	unsigned int CURRENT_PIVOT = 0;

	MPI_Init(NULL, NULL);
    int world_size;
    MPI_Comm_size(MPI_COMM_WORLD, &world_size);
	int world_rank;
    MPI_Comm_rank(MPI_COMM_WORLD, &world_rank);
    char processor_name[MPI_MAX_PROCESSOR_NAME];
    int name_len;
    MPI_Get_processor_name(processor_name, &name_len);

	for (int i = 0; i < N_ROWS; i++){
		for(int j = 0; j < N_COLS; j++){
			ELEMENT_TYPE val = (ELEMENT_TYPE) ((rand() % 200) - 100); // [-100, 100]
			
			#ifdef TEST
				#if (MPI3 ||MPI4)
					val = (ELEMENT_TYPE) (( ((i*P_NUM + world_rank)*N + j+3)
					*((i*P_NUM + world_rank)*N + j+3)
					*((i*P_NUM + world_rank)*N + j+3) )  % 29);
				#else
				val = (ELEMENT_TYPE) (( ((world_rank*(N_ROWS) +i)*N + j+3)
					*((world_rank*(N_ROWS) +i)*N + j+3)
					*((world_rank*(N_ROWS) +i)*N + j+3) )   % 29);
				#endif
			#endif
			a1[i][j] = val;

		}
	}

	time_t startTime;
  	startTime = time(NULL);

	clock_t start, finish;
	start = clock();

	#ifdef MPI1 
		// NO LOAD BALANCING (NAIVE)
		while (CURRENT_PIVOT < LOOP_N){
			int sync_tag = 0; // 不用改
			int pivot_rank = CURRENT_PIVOT / (N / P_NUM);
			int pivot_row_number = CURRENT_PIVOT % (N / P_NUM); 
			if (world_rank == pivot_rank){
				int done;
				for (int p = 0; p < pivot_rank; p++){
					MPI_Recv(&done, 1, MPI_INT, p, sync_tag, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
					MPI_Send(&a1[pivot_row_number][0], N_COLS, MPI_ELEMENT_TYPE, p, sync_tag, MPI_COMM_WORLD);
				}
				for (int p = pivot_rank + 1; p < P_NUM; p++){
					MPI_Recv(&done, 1, MPI_INT, p, sync_tag, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
					MPI_Send(&a1[pivot_row_number][0], N_COLS, MPI_ELEMENT_TYPE, p, sync_tag, MPI_COMM_WORLD);
				}
				for(int tj = 0; tj < N; tj++){
					pivot_row[tj] = a1[pivot_row_number][tj];
				}
			} else {
				int done = 1;
				MPI_Send(&done, 1, MPI_INT, pivot_rank, sync_tag, MPI_COMM_WORLD);
				MPI_Recv(&pivot_row, N_COLS, MPI_ELEMENT_TYPE, pivot_rank, sync_tag, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
			}

			int j_start = 0;
			if (world_rank == pivot_rank){
				j_start = ( CURRENT_PIVOT ) % (N_ROWS);
				for(int j = j_start+1; j < N_ROWS; j++){
					ELEMENT_TYPE ratio = a1[j][CURRENT_PIVOT] / pivot_row[CURRENT_PIVOT];
				for(int k = CURRENT_PIVOT; k < N_COLS; k++){
					a1[j][k] -= ratio * pivot_row[k] ;
				}}
			}else{
				if (CURRENT_PIVOT > N_ROWS * world_rank){

				} else{
					for(int j = j_start; j < N_ROWS; j++){
						ELEMENT_TYPE ratio = a1[j][CURRENT_PIVOT] / pivot_row[CURRENT_PIVOT];
					for(int k = CURRENT_PIVOT; k < N_COLS; k++){
						a1[j][k] -= ratio * pivot_row[k] ;
					}}
				}
			}
			CURRENT_PIVOT++;

		}
	#elif MPI2
		// NO LOAD BALANCING (NAIVE)
		while (CURRENT_PIVOT < LOOP_N){
			int sync_tag = 0;
			int pivot_rank = CURRENT_PIVOT / (N / P_NUM);
			int pivot_row_number = CURRENT_PIVOT % (N / P_NUM); 
			int cols_to_process = N_COLS - CURRENT_PIVOT;
			if (world_rank == pivot_rank){
				int done;
				for (int p = 0; p < pivot_rank; p++){
					MPI_Recv(&done, 1, MPI_INT, p, sync_tag, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
					MPI_Send(&a1[pivot_row_number][CURRENT_PIVOT], cols_to_process, MPI_ELEMENT_TYPE, p, sync_tag, MPI_COMM_WORLD);
				}
				for (int p = pivot_rank + 1; p < P_NUM; p++){
					MPI_Recv(&done, 1, MPI_INT, p, sync_tag, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
					MPI_Send(&a1[pivot_row_number][CURRENT_PIVOT], cols_to_process, MPI_ELEMENT_TYPE, p, sync_tag, MPI_COMM_WORLD);
				}
				for(int tj = 0; tj < N; tj++){
					pivot_row[tj] = a1[pivot_row_number][tj];
				}
			} else {
				int done = 1;
				MPI_Send(&done, 1, MPI_INT, pivot_rank, sync_tag, MPI_COMM_WORLD);
				MPI_Recv(&pivot_row[CURRENT_PIVOT], cols_to_process, MPI_ELEMENT_TYPE, pivot_rank, sync_tag, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
				
			}

			int j_start = 0;
			if (world_rank == pivot_rank){
				j_start = ( CURRENT_PIVOT ) % (N_ROWS); 
				for(int j = j_start+1; j < N_ROWS; j++){
					ELEMENT_TYPE ratio = a1[j][CURRENT_PIVOT] / pivot_row[CURRENT_PIVOT];
				for(int k = CURRENT_PIVOT; k < N_COLS; k++){
					a1[j][k] -= ratio * pivot_row[k] ;
				}}
			}else{
				if (CURRENT_PIVOT > N_ROWS * world_rank){
				
				} else{
					for(int j = j_start; j < N_ROWS; j++){
						ELEMENT_TYPE ratio = a1[j][CURRENT_PIVOT] / pivot_row[CURRENT_PIVOT];
					for(int k = CURRENT_PIVOT; k < N_COLS; k++){
						a1[j][k] -= ratio * pivot_row[k] ;
					}}
				}
			}

			CURRENT_PIVOT++;

		}
	#elif MPI3
		// LOAD balance by interleave
		int CURRENT_PROCESSOR = 0;
		int CURRENT_LOCAL_ROW = 0;

		while (CURRENT_PIVOT < LOOP_N){

			int sync_tag = 0; // 不用改
			int pivot_rank = CURRENT_PROCESSOR;
			int pivot_row_number = CURRENT_LOCAL_ROW; 
			int cols_to_process = N_COLS - CURRENT_PIVOT;
			if (world_rank == pivot_rank){

				int done;
				for (int p = 0; p < pivot_rank; p++){
					MPI_Recv(&done, 1, MPI_INT, p, sync_tag, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
					MPI_Send(&a1[pivot_row_number][CURRENT_PIVOT], cols_to_process, MPI_ELEMENT_TYPE, p, sync_tag, MPI_COMM_WORLD);
				}
				for (int p = pivot_rank + 1; p < P_NUM; p++){
					MPI_Recv(&done, 1, MPI_INT, p, sync_tag, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
					MPI_Send(&a1[pivot_row_number][CURRENT_PIVOT], cols_to_process, MPI_ELEMENT_TYPE, p, sync_tag, MPI_COMM_WORLD);
				}

				for(int tj = 0; tj < N; tj++){
					pivot_row[tj] = a1[pivot_row_number][tj];
				}
			} else {
				int done = 1;
				MPI_Send(&done, 1, MPI_INT, pivot_rank, sync_tag, MPI_COMM_WORLD);
				MPI_Recv(&pivot_row[CURRENT_PIVOT], cols_to_process, MPI_ELEMENT_TYPE, pivot_rank, sync_tag, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
			}

			int j_start;
			if (world_rank == pivot_rank || world_rank < CURRENT_PROCESSOR){
				j_start = CURRENT_LOCAL_ROW + 1; 
			}else{
				j_start = CURRENT_LOCAL_ROW; 
			}

			for(int j = j_start; j < N_ROWS; j++){
				ELEMENT_TYPE ratio = a1[j][CURRENT_PIVOT] / pivot_row[CURRENT_PIVOT];
			for(int k = CURRENT_PIVOT; k < N_COLS; k++){
				a1[j][k] -= ratio * pivot_row[k] ;
			}}


			CURRENT_PROCESSOR++;
			if(CURRENT_PROCESSOR == P_NUM){
				CURRENT_PROCESSOR = 0;
				CURRENT_LOCAL_ROW++;
			}else{
				//啥都不做
			}
			CURRENT_PIVOT++;
		}

	#elif MPI4
		int CURRENT_PROCESSOR = 0;
		int CURRENT_LOCAL_ROW = 0;

		while (CURRENT_PIVOT < LOOP_N){
			int sync_tag = 0; // 不用改
			int pivot_rank = CURRENT_PROCESSOR;
			int pivot_row_number = CURRENT_LOCAL_ROW; 
			int cols_to_process = N_COLS - CURRENT_PIVOT;
			if (world_rank == pivot_rank){

				// memcpy(&pivot_row[CURRENT_PIVOT], &a1[pivot_row_number][CURRENT_PIVOT], cols_to_process);
				for(int tj = CURRENT_PIVOT; tj < N_COLS; tj++){
					pivot_row[tj] = a1[pivot_row_number][tj];
				}
			} 
			else {

			}
			MPI_Bcast(&pivot_row[CURRENT_PIVOT], cols_to_process, MPI_ELEMENT_TYPE,
					pivot_rank, MPI_COMM_WORLD);
			

			int j_start;
			if (world_rank == pivot_rank || world_rank < CURRENT_PROCESSOR){
				j_start = CURRENT_LOCAL_ROW + 1; 
			}else{
				j_start = CURRENT_LOCAL_ROW; 
			}

			ELEMENT_TYPE denom = pivot_row[CURRENT_PIVOT];
			for(int j = j_start; j < N_ROWS; j++){
				ELEMENT_TYPE ratio = a1[j][CURRENT_PIVOT] / denom;
			for (int kk = CURRENT_PIVOT ; kk < N_COLS; kk++){
				a1[j][kk] -= ratio * pivot_row[kk] ;
			}}
			
			CURRENT_PROCESSOR++;
			if(CURRENT_PROCESSOR == P_NUM){
				CURRENT_PROCESSOR = 0;
				CURRENT_LOCAL_ROW++;
			}
			CURRENT_PIVOT++;
		}
	#else
			// vanilla matrix forward elimination
			for(int i = 0; i < N_ROWS - 1; i++){
			for(int j = i+1; j < N_ROWS; j++){
				ELEMENT_TYPE ratio = a1[j][i] / a1[i][i];
			for(int k = i; k < N_COLS; k++){
				a1[j][k] -= ratio * a1[i][k] ;
			}}}
	#endif


    finish = clock();

	#ifdef DEBUG_PRINT
		printf("TOTAL TIME = %fms\n", (double ) (finish - start) / CLOCKS_PER_SEC * 1000);
	#endif

	#ifdef DEBUG_PRINT_ARRAY
		#if (MPI3 || MPI4)
			int main_rank = 0;
			if(world_rank == main_rank){
				
				for (int i = 0; i < (N / P_NUM); i++){

					printArrayRow((ELEMENT_TYPE*)a1, i);
					for (int p = 1; p < P_NUM; p++){
						int goPrint = 1;
						MPI_Send(&goPrint, 1, MPI_INT, p, p, MPI_COMM_WORLD);
						int done = 1;
						int status;
						MPI_Recv(&done, 1, MPI_INT, p, p, MPI_COMM_WORLD, MPI_STATUS_IGNORE );
						
						system("");
					}
				}

			} else {
				for (int i = 0; i < (N/P_NUM); i++){
					
					int goPrint = 1;
					MPI_Recv(&goPrint, 1, MPI_INT, main_rank, world_rank, MPI_COMM_WORLD, MPI_STATUS_IGNORE );
					printArrayRow((ELEMENT_TYPE* ) a1, i);
					int done = 1;
					
					MPI_Send(&done, 1, MPI_INT, main_rank, world_rank, MPI_COMM_WORLD);

				}
			}
		#else

			int main_rank = 0;
			if(world_rank == main_rank){
				printArray((ELEMENT_TYPE*)a1, "a", world_rank);
				for (int p = 1; p < P_NUM; p++){
					int goPrint = 1;
					MPI_Send(&goPrint, 1, MPI_INT, p, 0, MPI_COMM_WORLD);
					int done = 1;
					MPI_Recv(&done, 1, MPI_INT, p, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE );
				}
				for (int p = 1; p < P_NUM; p++){
					int goPrint = 1;
					MPI_Send(&goPrint, 1, MPI_INT, p, 0, MPI_COMM_WORLD);
				}

			} else {
				int goPrint = 1;
				MPI_Recv(&goPrint, 1, MPI_INT, main_rank, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE );
				printArray((ELEMENT_TYPE*)a1, "a", world_rank);
				int done = 1;
				MPI_Send(&done, 1, MPI_INT, main_rank, 0, MPI_COMM_WORLD);
				MPI_Recv(&goPrint, 1, MPI_INT, main_rank, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
			}
		#endif
	#endif

	#ifdef TIMER
	printf("(%d) %f\n", world_rank, (double) (finish - start) / CLOCKS_PER_SEC);
	#endif

    MPI_Finalize();



	return 0;

}
