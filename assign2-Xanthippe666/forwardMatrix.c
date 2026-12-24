#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <assert.h>

#include <immintrin.h>
#include <xmmintrin.h>

//#define FLOAT


// FIX TEST CASE TO 4
#ifdef TEST
//#	#define MATRIX_SIZE 16
//	#define FLOAT
#endif

#ifdef INT
#define ELEMENT_TYPE int
#endif

#ifdef FLOAT
#define ELEMENT_TYPE float
#endif

#ifdef DOUBLE
#define ELEMENT_TYPE double
#endif

void printArray(ELEMENT_TYPE* arr,unsigned int N, char* name){
	printf("PRINTING - %s array\n", name);
	for (int i = 0; i < N; i++){
		for(int j = 0; j < N; j++){
			#ifdef FLOAT
				printf("%.2f\t",arr[i*N + j]);
			#endif
			#ifdef INT
				printf("%d\t",arr[i*N + j]);
			#endif
			#ifdef DOUBLE
				printf("%.2lf\t",arr[i*N + j]);
			#endif
		}
		printf("\n");
	}
}

void printArray2(ELEMENT_TYPE* arr,unsigned int N, unsigned int actualN, char* name){
	printf("PRINTING - %s array\n", name);
	for (int i = 0; i < N; i++){
		for(int j = 0; j < N; j++){
			#ifdef FLOAT
				printf("%.2f\t",arr[i*actualN + j]);
			#endif
			#ifdef INT
				printf("%d\t",arr[i*actualN + j]);
			#endif
			#ifdef DOUBLE
				printf("%.2lf\t",arr[i*actualN + j]);
			#endif
		}
		printf("\n");
	}
}

// part of .DATA section of program


// PAD THE MATRIX
#ifdef OPT1
ELEMENT_TYPE a1[MATRIX_SIZE+1][MATRIX_SIZE+1];
#elif OPT2
ELEMENT_TYPE a1[MATRIX_SIZE+3][MATRIX_SIZE+3];
#elif OPT3
ELEMENT_TYPE a1[MATRIX_SIZE+3][MATRIX_SIZE+3];
ELEMENT_TYPE L[MATRIX_SIZE+3][MATRIX_SIZE+3];
ELEMENT_TYPE U[MATRIX_SIZE+3][MATRIX_SIZE+3];

#elif OPT_NEW
ELEMENT_TYPE a1[MATRIX_SIZE+3][MATRIX_SIZE+3];
#elif MPI_1
ELEMENT_TYPE a1[MATRIX_SIZE+3][MATRIX_SIZE+3];
#else
ELEMENT_TYPE a1[MATRIX_SIZE][MATRIX_SIZE];
#endif



int main(){
	unsigned int N = MATRIX_SIZE;
	
	for (int i = 0; i < N; i++){
		for(int j = 0; j < N; j++){
			ELEMENT_TYPE val = (ELEMENT_TYPE) ((rand() % 200) - 100); // [-100, 100]
			ELEMENT_TYPE val2 = (ELEMENT_TYPE) ((rand() % 200) - 100); // [-100, 100]
			
			#ifdef TEST
				val = (ELEMENT_TYPE) ((i*N + j+3)*(i*N + j+3) *(i*N + j+3)  % 29);
			#endif

			
			a1[i][j] = val;

			#ifdef OPT3
				L[i][j] = (ELEMENT_TYPE) 0.0;
				U[i][j] = (ELEMENT_TYPE) 0.0;
			#endif	

		}
	}

	time_t startTime;
  	startTime = time(NULL);

	clock_t start, finish;
	start = clock();

		#ifdef OPT0
			for(int i = 0; i < N - 1; i++){
			for(int j = i+1; j < N; j++){				
			for(int k = i; k < N; k++){	
				ELEMENT_TYPE ratio = a1[j][i] / a1[i][i];	
				a1[j][k] -= ratio * a1[i][k] ;
			}}}
		#elif OPT2
			for(int i = 0; i < N - 1; i++){
				ELEMENT_TYPE denom = a1[i][i];
			for(int j = i+1; j < N; j+=2){
				ELEMENT_TYPE ratio1 = a1[j][i] /denom;
				ELEMENT_TYPE ratio2 = a1[j+1][i] /denom;
			for(int k = i; k < N ; k+=2){
				a1[j][k] -= ratio1 * a1[i][k];
				a1[j+1][k] -= ratio2 * a1[i][k];
				a1[j][k+1] -= ratio1 * a1[i][k+1] ;
				a1[j+1][k+1] -= ratio2 * a1[i][k+1] ;
			}}}
		#elif OPT3
			for(int i = 0; i < N - 1; i++){
				ELEMENT_TYPE denom = a1[i][i];
			for(int j = i+1; j < N; j++){
				ELEMENT_TYPE ratio1 = -a1[j][i] /denom;
				__m128 ratio_vector = _mm_load1_ps(&ratio1);
			for(int k = i; k < N ; k+=4){
				__m128 a_vector = _mm_loadu_ps(&a1[j][k]);
				__m128 pivot_vector = _mm_loadu_ps(&a1[i][k]);

				// __m128 temp = _mm_fmadd_ps(a_vector, ratio_vector, pivot_vector);
				__m128 temp = _mm_mul_ps(ratio_vector, pivot_vector);
				temp = _mm_add_ps(a_vector, temp);

				_mm_storeu_ps(&a1[j][k], temp);

			}}}
		#elif OPT3_1
			int BLOCKSIZE = 64;
			int flag = 1;

			for(int i = 0; i < N - 1; i++){
				ELEMENT_TYPE denom = a1[i][i];

		for(int kk = i+1; kk < N - BLOCKSIZE; kk+=BLOCKSIZE){
			flag = 1;	
			for(int jj = i+1; jj < N - BLOCKSIZE; jj+=BLOCKSIZE){
			


			for(int j = jj; j < jj + BLOCKSIZE; j++){
				ELEMENT_TYPE ratio1 = -a1[j][i] /denom;
				__m128 ratio_vector = _mm_load1_ps(&ratio1);
				
			a1[j][i] = 0.0;
					
			for(int k = kk; k <kk+ BLOCKSIZE ; k+=4){
				__m128 a_vector = _mm_loadu_ps(&a1[j][k]);
				__m128 pivot_vector = _mm_loadu_ps(&a1[i][k]);

				__m128 temp = _mm_mul_ps(ratio_vector, pivot_vector);
				temp = _mm_add_ps(a_vector, temp);

				_mm_storeu_ps(&a1[j][k], temp);

			}}

			}}
			//continue;	
			int jj = flag ? i+1:N-BLOCKSIZE;
			//int kk = i + 1 > N-BLOCKSIZE? i+1:N-BLOCKSIZE;	

			for(int j = jj; j < N; j++){
				ELEMENT_TYPE ratio1 = -a1[j][i] /denom;
				__m128 ratio_vector = _mm_load1_ps(&ratio1);
				
			a1[j][i] = 0.0;
					
			for(int k = jj; k < N; k+=4){
				__m128 a_vector = _mm_loadu_ps(&a1[j][k]);
				__m128 pivot_vector = _mm_loadu_ps(&a1[i][k]);

				__m128 temp = _mm_mul_ps(ratio_vector, pivot_vector);
				temp = _mm_add_ps(a_vector, temp);

				_mm_storeu_ps(&a1[j][k], temp);

			}}



			}	
		#elif OPT3_0
		for(int i = 0; i < N - 1; i++){
			


			for(int j = i+1; j < j_split; j++){				
			for(int k = i; k < i_split; k++){	
	
				ELEMENT_TYPE ratio = a1[j][i] / a1[i][i];	
				a1[j][k] -= ratio * a1[i][k] ;
			}}

		}

		#elif OPT3_1
		for(int i = 0; i < N - 1; i++){
			//int j_split = (int) ((N+i+1)/2);
			//int i_split =(int) ((N+i)/2);
			//printf("%d\t%d\n", j_split, i_split);
			for(int j = i+1; j < N; j++){				
			for(int k = i; k < N; k++){	
				ELEMENT_TYPE ratio = a1[j][i] / a1[i][i];	
				a1[j][k] -= ratio * a1[i][k] ;
			}}

/*
			for(int j = i+1 ; j < j_split; j++){				
			for(int k = i_split; k < N; k++){	
				ELEMENT_TYPE ratio = a1[j][i] / a1[i][i];	
				a1[j][k] -= ratio * a1[i][k] ;
			}}
*/
		/*	
			for(int j = j_split; j < N; j++){				
			for(int k = i; k < N; k++){	
				ELEMENT_TYPE ratio = a1[j][i] / a1[i][i];	
				a1[j][k] -= ratio * a1[i][k] ;
			}}
		*/	
/*
			for(int j = j_split; j < N; j++){				
			for(int k = i_split; k < N; k++){	
				ELEMENT_TYPE ratio = a1[j][i] / a1[i][i];	
				a1[j][k] -= ratio * a1[i][k] ;
			}}
*/

		}
		

		#elif OPT3_11
			for(int i = 0; i < N - 1; i++){
				ELEMENT_TYPE denom = a1[i][i];
				int j_split = (int) ((N+i+1)/2);
				int i_split =(int) ((N+i)/2);
			

			//block 1

			for(int j = i+1; j < j_split; j++){
				ELEMENT_TYPE ratio1 = -a1[j][i] /denom;
				__m128 ratio_vector = _mm_load1_ps(&ratio1);
			for(int k = i; k < i_split ; k+=4){
				__m128 a_vector = _mm_loadu_ps(&a1[j][k]);
				__m128 pivot_vector = _mm_loadu_ps(&a1[i][k]);

				__m128 temp = _mm_mul_ps(ratio_vector, pivot_vector);
				temp = _mm_add_ps(a_vector, temp);

				_mm_storeu_ps(&a1[j][k], temp);

			}}

			// block 2
			for(int j = i+1; j < j_split; j++){
				ELEMENT_TYPE ratio1 = -a1[j][i] /denom;
				__m128 ratio_vector = _mm_load1_ps(&ratio1);
			for(int k = i_split; k < N ; k+=4){
				__m128 a_vector = _mm_loadu_ps(&a1[j][k]);
				__m128 pivot_vector = _mm_loadu_ps(&a1[i][k]);

				__m128 temp = _mm_mul_ps(ratio_vector, pivot_vector);
				temp = _mm_add_ps(a_vector, temp);

				_mm_storeu_ps(&a1[j][k], temp);

			}}

			//block 3

			for(int j = j_split; j < N; j++){
				ELEMENT_TYPE ratio1 = -a1[j][i] /denom;
				__m128 ratio_vector = _mm_load1_ps(&ratio1);
			for(int k = i; k < i_split ; k+=4){
				__m128 a_vector = _mm_loadu_ps(&a1[j][k]);
				__m128 pivot_vector = _mm_loadu_ps(&a1[i][k]);

				__m128 temp = _mm_mul_ps(ratio_vector, pivot_vector);
				temp = _mm_add_ps(a_vector, temp);

				_mm_storeu_ps(&a1[j][k], temp);

			}}

			// block 4
			for(int j = j_split; j < N; j++){
				ELEMENT_TYPE ratio1 = -a1[j][i] /denom;
				__m128 ratio_vector = _mm_load1_ps(&ratio1);
			for(int k = i_split; k < N ; k+=4){
				__m128 a_vector = _mm_loadu_ps(&a1[j][k]);
				__m128 pivot_vector = _mm_loadu_ps(&a1[i][k]);

				__m128 temp = _mm_mul_ps(ratio_vector, pivot_vector);
				temp = _mm_add_ps(a_vector, temp);

				_mm_storeu_ps(&a1[j][k], temp);

			}}



			}

		#elif OPT3_LU
			// LU decomposition
			for(int k = 0; k < N; k++){
				for(int t = 1; t < k-1;t++){
			
				for(int j = k; j < N; j++){
//					for(int t = 1; t < k-1;t++){
						U[k][j] -= L[k][t]*U[t][j];
					}
				}
				
				for(int t = 1; t < k-1; t++){
	
				for(int i = k; i < N; i++){
//					for(int t = 1; t < k-1; t++){
						L[i][k] -= L[i][t]*U[t][k];
					}
				}

				for(int i = k; i < N; i++){
					U[k][i] += a1[k][i];
					L[i][k] += a1[i][k];
					L[i][k] /= U[k][k];
				}

			}	
		#elif OPT1
			for(int i = 0; i < N; i++){
			for(int j = i+1; j < N; j++){
				ELEMENT_TYPE ratio = a1[j][i] / a1[i][i];
			for(int k = i; k < N; k++){
				a1[j][k] -= ratio * a1[i][k] ;
			}}}
		#endif

    	finish = clock();
	#ifdef TEST
		#ifdef OPT1
		printArray2((ELEMENT_TYPE*)a1, N, N+1, "a");
		#elif OPT2
		printArray2((ELEMENT_TYPE*)a1, N,N+3, "a");
		#elif OPT3
		printArray2((ELEMENT_TYPE*)a1, N,N+3, "a");
		//printArray2((ELEMENT_TYPE*)U, N, N+3, "U");
		//printArray2((ELEMENT_TYPE*)L, N, N+3, "L");
		#elif OPT_NEW
		printArray2((ELEMENT_TYPE*)a1, N,N+3, "a");
		#else
		printArray((ELEMENT_TYPE*)a1, N, "a");
		#endif
	#endif

	printf("%f", (double) (finish - start) / CLOCKS_PER_SEC);

	return 0;

}
