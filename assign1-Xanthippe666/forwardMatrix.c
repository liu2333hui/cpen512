#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <assert.h>

#include <immintrin.h>
#include <xmmintrin.h>

#define FLOAT

#ifdef TEST
	#define MATRIX_SIZE 8
#endif

#ifdef FLOAT
#define ELEMENT_TYPE float
#endif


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


#ifdef OPT1
ELEMENT_TYPE a1[MATRIX_SIZE+1][MATRIX_SIZE+1];
#elif OPT2
ELEMENT_TYPE a1[MATRIX_SIZE+3][MATRIX_SIZE+3];
#elif OPT3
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
		#elif OPT1
			for(int i = 0; i < N; i++){
			for(int j = i+1; j < N; j++){
				ELEMENT_TYPE ratio = a1[j][i] / a1[i][i];
			for(int k = i; k < N; k++){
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
		#endif







    	finish = clock();
	#ifdef TEST
		#ifdef OPT1
		printArray2((ELEMENT_TYPE*)a1, N, N+1, "a");
		#elif OPT2
		printArray2((ELEMENT_TYPE*)a1, N,N+3, "a");
		#elif OPT3
		printArray2((ELEMENT_TYPE*)a1, N,N+3, "a");
		#else
		printArray2((ELEMENT_TYPE*)a1,N, N, "a");
		#endif
	#else
	printf("%f", (double) (finish - start) / CLOCKS_PER_SEC);
	#endif

	return 0;

}
