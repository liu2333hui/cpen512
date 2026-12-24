
#include "cuda_runtime.h" // CUDA运行时API
#include "device_launch_parameters.h"

#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <assert.h>


#define MATRIX_SIZE 16
#define BLOCK_SIZE 16
#define BLOCK_X 4
#define BLOCK_Y 4

#define TEST
#define KERNEL_0
//#define KERNEL_0_1
//#define KERNEL_1
// #define KERNEL_2


cudaError_t addWithCuda(float* a);

__global__ void matrixForwardElimination0_0(float* a) {

	const int tidc = threadIdx.x;
	const int tidr = threadIdx.y;
	const int bidc = blockDim.x * blockIdx.x;
	const int bidr = blockDim.y * blockIdx.y;

	int j = tidc + bidc;
	int k = tidr + bidr;

	__shared__ float sharedA[BLOCK_SIZE][BLOCK_SIZE];
	__shared__ float pivot[BLOCK_SIZE];
	__shared__ float pivot_num;

	for (int i = 0; i < MATRIX_SIZE ; i++) {

		sharedA[threadIdx.x][threadIdx.y] = a[j*MATRIX_SIZE + k];
		if (threadIdx.y == 0) {
			pivot[threadIdx.x] = a[i*MATRIX_SIZE + threadIdx.x];
			pivot_num = a[i*MATRIX_SIZE + i];
		}
		__syncthreads();

		float ratio = pivot[tidc] / pivot_num;
		if (j >= i + 1 && k >= i){
			sharedA[tidc][tidr] -= ratio * a[i*MATRIX_SIZE + k];
		}
			
		__syncthreads();
	}

}


// linear system equation solving with shared memory
__global__ void matrixForwardElimination(float* a) {

	int j = threadIdx.x + blockDim.x * blockIdx.x; //row access
	int k = threadIdx.y + blockDim.y * blockIdx.y; //column access

	int block_j = blockDim.x * blockIdx.x;
	int block_k = blockDim.y * blockIdx.y;

	__shared__ float pivot_row[BLOCK_X];
	__shared__ float multipler_col[BLOCK_Y];
	__shared__ float pivot;

	//extern __shared__ int smem[];
	//smem[i] = a[i];
	//__syncthreads();
	//float temp = a[j*MATRIX_SIZE + k];
	int flagx = (threadIdx.x == 0);
	int flagy = (threadIdx.y == 0);
	int flagp = (threadIdx.x == BLOCK_X - 1 && threadIdx.y == BLOCK_Y - 1);
	for (int i = 0; i < MATRIX_SIZE ; i++) {

	//	if(block_j <= i || block_k < i){
	//			break;
//		}
		if (flagx) {
			multipler_col[threadIdx.y] = a[i*MATRIX_SIZE + k];
		}else if (flagy) {
			pivot_row[threadIdx.x] = a[j*MATRIX_SIZE + i];
		}
		else if (flagp) {
			pivot = a[i*MATRIX_SIZE + i];
		}
		__syncthreads();
		a[j*MATRIX_SIZE + k] -= pivot_row[threadIdx.x] / pivot * multipler_col[threadIdx.y];
		__syncthreads();

	}
}


__global__ void forwardElimBlocked(float* a) {

	int j = threadIdx.x ;
	int k = threadIdx.y ;

	for (int i = 0; i < MATRIX_SIZE - 1; i++) {

		//int BLOCK_X = (i + BLOCK_SIZE - 1) / BLOCK_SIZE;
		//int BLOCK_Y = (i + BLOCK_SIZE - 1) / BLOCK_SIZE;

		float ratio = a[j*MATRIX_SIZE + i] / a[i*MATRIX_SIZE + i];

		if (k < MATRIX_SIZE && j < MATRIX_SIZE
			&& j >= i + 1 && k >= i) {
			a[j*MATRIX_SIZE + k] -= ratio * a[i*MATRIX_SIZE + k];
		}

		__syncthreads(); // other synch? device sync?
	}

}



__global__ void forwardOnePivot(float* a, int i) {

	int j = threadIdx.x + blockDim.x * blockIdx.x + (i + 1);
	int k = threadIdx.y + blockDim.y * blockIdx.y + (i);
	//extern __shared__ int smem[];
	//smem[i] = a[i];
	//__syncthreads();

	//float ratio = a[j*MATRIX_SIZE + i] / a[i*MATRIX_SIZE + i];
	if (k < MATRIX_SIZE && j < MATRIX_SIZE) {
		a[j*MATRIX_SIZE + k] -= 
			__fdividef(a[j*MATRIX_SIZE + i], a[i*MATRIX_SIZE + i])
			* a[i*MATRIX_SIZE + k];
	}

}


void kernel(float* dev_a) {
#ifdef KERNEL_0
	// 实现1 - 一个大循环
	dim3 threadsPerBlock(BLOCK_X, BLOCK_Y); // 最大32 x 32
	printf("BLOCK SIZE (%d,%d)\n", BLOCK_X, BLOCK_Y);
	dim3 numBlocks((MATRIX_SIZE + threadsPerBlock.x-1) / threadsPerBlock.x, 
		(MATRIX_SIZE + threadsPerBlock.y - 1) / threadsPerBlock.y); // 才可以
	matrixForwardElimination <<<numBlocks, threadsPerBlock, (BLOCK_X+BLOCK_Y+2)*sizeof(float) >>> (dev_a);
#endif
#ifdef KERNEL_0_0
	// 实现1 - 一个大循环
	dim3 threadsPerBlock(BLOCK_SIZE, BLOCK_SIZE); // 最大32 x 32
	dim3 numBlocks((MATRIX_SIZE + threadsPerBlock.x - 1) / threadsPerBlock.x,
		(MATRIX_SIZE + threadsPerBlock.y - 1) / threadsPerBlock.y); // 才可以
	matrixForwardElimination0_0 << <numBlocks, threadsPerBlock,
		(BLOCK_SIZE+1)*(BLOCK_SIZE+1)*sizeof(float) + 1 >> > (dev_a);
#endif
	// 实现2 - 多个循环
#ifdef KERNEL_1
	for (int i = 0; i < MATRIX_SIZE-1; i++) {
		dim3 threadsPerBlock(BLOCK_SIZE, BLOCK_SIZE); // 最大32 x 32
		dim3 numBlocks((MATRIX_SIZE - i + threadsPerBlock.x - 1) / threadsPerBlock.x,
			(MATRIX_SIZE - i + threadsPerBlock.y - 1) / threadsPerBlock.y); // 才可以
		forwardOnePivot << <numBlocks, threadsPerBlock >> > (dev_a, i);
		//printf("Pivot %d, numBlocks (%d, %d)\n", i, numBlocks.x, numBlocks.y);
	}

#endif

#ifdef KERNEL_2
	dim3 threadsPerBlock(BLOCK_SIZE, BLOCK_SIZE); // 最大32 x 32
	dim3 numBlocks((MATRIX_SIZE + threadsPerBlock.x - 1) / threadsPerBlock.x,
		(MATRIX_SIZE + threadsPerBlock.y - 1) / threadsPerBlock.y); // 才可以
	forwardElimBlocked << <1, threadsPerBlock >> > (dev_a);
#endif
}

void printArray2(float* arr, unsigned int N, unsigned int actualN, char* name) {
	printf("PRINTING - %s array\n", name);
	for (int i = 0; i < N; i++) {
		for (int j = 0; j < N; j++) {
			printf("%.2f\t", arr[i*actualN + j]);
		}
		printf("\n");
	}
}

float main_matrix[MATRIX_SIZE*MATRIX_SIZE];

int main()
{
	// 初始化main_matrix
	for (int i = 0; i < MATRIX_SIZE; i++) {
		for (int j = 0; j < MATRIX_SIZE; j++) {
			float val = (float)((rand() % 200) - 100); // [-100, 100]
			#ifdef TEST
				val = (float)((i*MATRIX_SIZE + j + 3)*
					(i*MATRIX_SIZE + j + 3) *
					(i*MATRIX_SIZE + j + 3) % 29);
			#endif
			main_matrix[i*MATRIX_SIZE + j] = val;

		}
	}

    // Add vectors in parallel.
	cudaError_t cudaStatus;
	int num = 0;
	cudaDeviceProp prop;
	cudaStatus = cudaGetDeviceCount(&num);
	for (int i = 0; i < num; i++) {
		cudaGetDeviceProperties(&prop, i);
	}
	
	cudaStatus = addWithCuda( main_matrix);
    if (cudaStatus != cudaSuccess) {
        fprintf(stderr, "addWithCuda failed!");
        return 1;
    }

#ifdef TEST
	printArray2((float*)main_matrix, MATRIX_SIZE, MATRIX_SIZE, "a");
#endif

    // cudaDeviceReset must be called before exiting in order for profiling and
    // tracing tools such as Nsight and Visual Profiler to show complete traces.
    cudaStatus = cudaDeviceReset();
    if (cudaStatus != cudaSuccess) {
        fprintf(stderr, "cudaDeviceReset failed!");
        return 1;
    }

    return 0;
}

// 重点理解这个函数
cudaError_t addWithCuda(float * a)
{
    float* dev_a = 0; //GPU设备端数据指针
    cudaError_t cudaStatus; //状态指示

    // Choose which GPU to run on, change this on a multi-GPU system.
    cudaStatus = cudaSetDevice(0); //选择运行平台
    if (cudaStatus != cudaSuccess) {
        fprintf(stderr, "cudaSetDevice failed!  Do you have a CUDA-capable GPU installed?");
        goto Error;
    }


    cudaStatus = cudaMalloc((void**)&dev_a, MATRIX_SIZE*MATRIX_SIZE * sizeof(float));
    if (cudaStatus != cudaSuccess) {
        fprintf(stderr, "cudaMalloc failed!");
        goto Error;
    }

    // 拷贝数据到GPU
    cudaStatus = cudaMemcpy(dev_a, a, MATRIX_SIZE*MATRIX_SIZE * sizeof(float), cudaMemcpyHostToDevice);
    if (cudaStatus != cudaSuccess) {
        fprintf(stderr, "cudaMemcpy failed!");
        goto Error;
    }



	cudaEvent_t start, stop;
	cudaEventCreate(&start);
	cudaEventCreate(&stop);


	// 线程加共享内存
	cudaEventRecord(start, 0);

	// todos
	kernel(dev_a);
	/*
	for (int i = 0;i < 1000;i++)
	{
		addKernel_Th_sm << <1, size, size*sizeof(int), 0 >> > (dev_c, dev_a, dev_b);
	}*/


	cudaEventRecord(stop, 0);
	cudaEventSynchronize(stop);

	float tm;
	cudaEventElapsedTime(&tm, start, stop);
	printf("GPU Elapsed time for thread shared memory add:%.6f ms.\n", tm);

    // Check for any errors launching the kernel
    cudaStatus = cudaGetLastError();
    if (cudaStatus != cudaSuccess) {
        fprintf(stderr, "addKernel launch failed: %s\n", cudaGetErrorString(cudaStatus));
        goto Error;
    }
    
    // cudaDeviceSynchronize waits for the kernel to finish, and returns
    // any errors encountered during the launch.
    cudaStatus = cudaDeviceSynchronize();
    if (cudaStatus != cudaSuccess) {
        fprintf(stderr, "cudaDeviceSynchronize returned error code %d after launching addKernel!\n", cudaStatus);
        goto Error;
    }

    // Copy output vector from GPU buffer to host memory.
    cudaStatus = cudaMemcpy(a, dev_a, MATRIX_SIZE*MATRIX_SIZE * sizeof(float), cudaMemcpyDeviceToHost);
    if (cudaStatus != cudaSuccess) {
        fprintf(stderr, "cudaMemcpy failed!");
        goto Error;
    }

Error:
    cudaFree(dev_a);	// 释放GPU设备端内存
    
    return cudaStatus;
}
