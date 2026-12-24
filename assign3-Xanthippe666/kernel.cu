
#include "cuda_runtime.h" // CUDA运行时API
#include "device_launch_parameters.h"

#include <stdio.h>

cudaError_t addWithCuda(int *c, const int *a, const int *b, unsigned int size);

__global__ void addKernel_Th(int *c, const int *a, const int *b)
{
    int i = threadIdx.x;
	//int i = blockIdx.x;
    c[i] = a[i] + b[i];
}

__global__ void addKernel_Blk(int *c, const int *a, const int *b)
{
	//int i = threadIdx.x;
	int i = blockIdx.x;
	c[i] = a[i] + b[i];
}

__global__ void sharedKernel(int *c, const int *a)
{
	int i = threadIdx.x;
	extern __shared__ int smem[];
	smem[i] = a[i];
	__syncthreads();

	if (i == 0) { //0 号线程做平方和
		c[0] = 0;
		for (int d = 0; d < 5; d++) {
			c[0] += smem[d] * smem[d];
		}
	}
	if (i == 1) {
		c[1] = 0;
		for (int d = 0; d < 5; d++) {
			c[1] += smem[d];
		}
	} if (i == 2) {
		c[2] = 1;
		for (int d = 0; d < 5; d++) {
			c[2] *= smem[d];
		}
	}

}

int main()
{
    const int arraySize = 1024;
    //const int a[arraySize] = { 1, 2, 3, 4, 5 };
    //const int b[arraySize] = { 10, 20, 30, 40, 50 };
	int a[arraySize] = { 0 };
	int b[arraySize] = {};
    int c[arraySize] = { 0 };
	for (int i = 0; i < arraySize; i++) {
		a[i] = i;
		b[i] = arraySize - 1;
	}

    // Add vectors in parallel.
	cudaError_t cudaStatus;
	int num = 0;
	cudaDeviceProp prop;
	cudaStatus = cudaGetDeviceCount(&num);
	for (int i = 0; i < num; i++) {
		cudaGetDeviceProperties(&prop, i);
	}
	
	cudaStatus = addWithCuda(c, a, b, arraySize);
    if (cudaStatus != cudaSuccess) {
        fprintf(stderr, "addWithCuda failed!");
        return 1;
    }

	/*
    printf("{1,2,3,4,5} + {10,20,30,40,50} = {%d,%d,%d,%d,%d}\n",
        c[0], c[1], c[2], c[3], c[4]);

	printf("\t1+2+3+4+5 = %d\n\t1^2+2^2+3^2+4^2+5^2 = %d\n\t1*2*3*4*5 = %d\n\n\n\n\n\n", c[1], c[0], c[2]);
	*/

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
cudaError_t addWithCuda(int *c, const int *a, const int *b, unsigned int size)
{
    int *dev_a = 0; //GPU设备端数据指针
    int *dev_b = 0;
    int *dev_c = 0;
    cudaError_t cudaStatus; //状态指示

    // Choose which GPU to run on, change this on a multi-GPU system.
    cudaStatus = cudaSetDevice(0); //选择运行平台
    if (cudaStatus != cudaSuccess) {
        fprintf(stderr, "cudaSetDevice failed!  Do you have a CUDA-capable GPU installed?");
        goto Error;
    }

    // 分配GPU设备端内存
    cudaStatus = cudaMalloc((void**)&dev_c, size * sizeof(int));
    if (cudaStatus != cudaSuccess) {
        fprintf(stderr, "cudaMalloc failed!");
        goto Error;
    }

    cudaStatus = cudaMalloc((void**)&dev_a, size * sizeof(int));
    if (cudaStatus != cudaSuccess) {
        fprintf(stderr, "cudaMalloc failed!");
        goto Error;
    }

    cudaStatus = cudaMalloc((void**)&dev_b, size * sizeof(int));
    if (cudaStatus != cudaSuccess) {
        fprintf(stderr, "cudaMalloc failed!");
        goto Error;
    }

    // 拷贝数据到GPU
    cudaStatus = cudaMemcpy(dev_a, a, size * sizeof(int), cudaMemcpyHostToDevice);
    if (cudaStatus != cudaSuccess) {
        fprintf(stderr, "cudaMemcpy failed!");
        goto Error;
    }

    cudaStatus = cudaMemcpy(dev_b, b, size * sizeof(int), cudaMemcpyHostToDevice);
    if (cudaStatus != cudaSuccess) {
        fprintf(stderr, "cudaMemcpy failed!");
        goto Error;
    }


	cudaEvent_t start, stop;
	cudaEventCreate(&start);
	cudaEventCreate(&stop);

	// 线程
	cudaEventRecord(start, 0);
	for (int i = 0;i < 1000;i++)
	{
		addKernel_Th << <1, size >> > (dev_c, dev_a, dev_b);
	}
	cudaEventRecord(stop, 0);
	cudaEventSynchronize(stop);

	float tm;
	cudaEventElapsedTime(&tm, start, stop);
	printf("GPU Elapsed time for thread add:%.6f ms.\n", tm);

	// 块
	cudaEventRecord(start, 0);
	for (int i = 0;i < 1000;i++)
	{
		addKernel_Blk << <size, 1 >> > (dev_c, dev_a, dev_b);
	}
	cudaEventRecord(stop, 0);
	cudaEventSynchronize(stop);

	cudaEventElapsedTime(&tm, start, stop);
	printf("GPU Elapsed time for block add:%.6f ms.\n", tm);

    // 运行核函数
    //addKernel<<<1, size>>>(dev_c, dev_a, dev_b); //thread
	//addKernel << <size, 1 >> > (dev_c, dev_a, dev_b); //block
	/*
	cudaStream_t stream[5];
	for (int i = 0; i < 5; i++) {
		cudaStreamCreate(&stream[i]);
	}
	for (int i = 0; i < 5; i++) {
		addKernel <<<1,1,0,stream[i] >>> (dev_c+i, dev_a+i, dev_b+i); //stream/grid
	}*/
	//sharedKernel << <1, size, size * sizeof(int), 0 >> > (dev_c, dev_a);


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
    cudaStatus = cudaMemcpy(c, dev_c, size * sizeof(int), cudaMemcpyDeviceToHost);
    if (cudaStatus != cudaSuccess) {
        fprintf(stderr, "cudaMemcpy failed!");
        goto Error;
    }

Error:
    cudaFree(dev_c); // 释放GPU设备端内存
    cudaFree(dev_a);
    cudaFree(dev_b);
    
    return cudaStatus;
}
