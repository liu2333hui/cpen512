
#include "cuda_runtime.h" // CUDA运行时API
#include "device_launch_parameters.h"

#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <assert.h>


//#define MATRIX_SIZE 4096
//#define BLOCK_X 1 
//#define BLOCK_Y 512
//#define KERNEL_0
#define KERNEL_1
//#define TEST

cudaError_t addWithCuda(float* a);

__global__ void matrixForwardElimination(float* a) {

	int j = threadIdx.x + blockDim.x * blockIdx.x;
	int k = threadIdx.y + blockDim.y * blockIdx.y;
	//extern __shared__ int smem[];
	//smem[i] = a[i];
	//__syncthreads();

	for (int i = 0; i < MATRIX_SIZE - 1; i++) {
		/*
		for (int i = 0; i < N; i++) {
			for (int j = i + 1; j < N; j++) {
				ELEMENT_TYPE ratio = a1[j][i] / a1[i][i];
				for (int k = i; k < N; k++) {
					a1[j][k] -= ratio * a1[i][k];
				}
			}
		}*/
		float ratio = __fdividef(a[j*MATRIX_SIZE + i] , a[i*MATRIX_SIZE + i]);
		if (k < MATRIX_SIZE && j < MATRIX_SIZE
			&& j >= i + 1 && k >= i){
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
	//__shared__ float pivot;
	//__shared__ float multipler_col[BLOCK_X];
	//if(threadIdx.y == 0 && threadIdx.x == 0){
		//multipler_col[threadIdx.x] = a[j*MATRIX_SIZE + i];	
	//	pivot = a[i*MATRIX_SIZE+i];
	//}
	//__syncthreads();

	//float ratio = a[j*MATRIX_SIZE + i] / a[i*MATRIX_SIZE + i];
	if (k < MATRIX_SIZE && j < MATRIX_SIZE) {
		a[j*MATRIX_SIZE + k] -= 
			//__fdividef(multipler_col[threadIdx.x],a[i*MATRIX_SIZE + i])
			__fdividef(a[j*MATRIX_SIZE + i],a[i*MATRIX_SIZE + i])		
			//__fdividef(a[j*MATRIX_SIZE + i],pivot)				
			* a[i*MATRIX_SIZE + k];
	}

}


void kernel(float* dev_a) {
#ifdef KERNEL_0
	// 实现1 - 一个大循环
	dim3 threadsPerBlock(BLOCK_X, BLOCK_Y); // 最大32 x 32
	dim3 numBlocks((MATRIX_SIZE + threadsPerBlock.x-1) / threadsPerBlock.x, 
		(MATRIX_SIZE + threadsPerBlock.y - 1) / threadsPerBlock.y); // 才可以
	matrixForwardElimination <<<numBlocks, threadsPerBlock >>> (dev_a);
#endif
	// 实现2 - 多个循环
#ifdef KERNEL_1
	for (int i = 0; i < MATRIX_SIZE-1; i++) {
		dim3 threadsPerBlock(BLOCK_X, BLOCK_Y); // 最大32 x 32
		dim3 numBlocks((MATRIX_SIZE - i-1 +threadsPerBlock.x) / threadsPerBlock.x,
			(MATRIX_SIZE - i +threadsPerBlock.y) / threadsPerBlock.y); // 才可以
		forwardOnePivot << <numBlocks, threadsPerBlock  >> > (dev_a, i); //dev_a[i*MATRIX_SIZE + i]);
		//printf("Pivot %d, numBlocks (%d, %d)\n", i, numBlocks.x, numBlocks.y);
	}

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
			int range = 100;
			float val = (float)((rand() % (2*range)) - range); // [-100, 100]
			#ifdef TEST
				val = (float)((i*MATRIX_SIZE + j + 3)*
					(i*MATRIX_SIZE + j + 3) *
					(i*MATRIX_SIZE + j + 5) % 29);
			#endif
			//main_matrix[i*MATRIX_SIZE + j] = val;
			if(j < i){
				main_matrix[i*MATRIX_SIZE + j] = 1.0;
			}else if (j == i){
				main_matrix[i*MATRIX_SIZE + j] = 24.0;
			}else{
				main_matrix[i*MATRIX_SIZE + j] = -1.0;
			}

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
	printArray2((float*)main_matrix, MATRIX_SIZE, MATRIX_SIZE,(char*) "a");
#endif

    for(int i = 0; i < MATRIX_SIZE; i++){
	for(int j =0 ; j < i; j++){
		float val = main_matrix[i*MATRIX_SIZE+j];
		assert (val < 0.1 && val > -0.1);
			
		
	}
    }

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
