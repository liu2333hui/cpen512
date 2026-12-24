# CPEN 512 Assignment -PThread to parallelize Forward Matrix Elimination

JAY ZHE-AN MOK

53921268

## Introduction

The source code for the CPU-optimized code is in "forwardMatrix.c". There are three optimization versions, OPT1, OPT2, OPT3.

The source code for the MPI-optimized code is in "ThreadForwardMatrix.c". There are a number of different optimizations. The fastest one is THREADING2 (load-balanced continuous rows). THREADING3 is the skipping row/interleave implementation.

For the PTHREAD case, there are also more defines to:
1. pick the barrier type
2. pick the kernel for matrix elimination

BARRIER_0 is the default Pthread_barrier
BARRIER_1 is the custom centralized barrier
BARRIER_2 is the custom centralized barrier with reverse-sense
BARRIER_3 is the custom centralized barrier with reverse-sense and atomic instructions
BARRIER_4 is the custom dissemination barrier

KERNEL1 is basic forward elimination code
KERNEL2 is loop-urnoll
KERNEL3 is tiling
KERNEL4 is tiling plus loop-unroll
KERNEL5 is SIMD

## fastest CPU-optimized
1. to run the fastest CPU-optimized version as of now (4096x4096 matrix), run
	
	`gcc -DFLOAT -O3 -m32 -msse -msse2 -funroll-loops -ffast-math -ftree-vectorize -DMATRIX_SIZE=4096 -DOPT3 forwardMatrix.c -o fastest.exe -mtune=opteron -march=opteron`
	
	`./fastest.exe`

Replace -DMATRIX_SIZE=4096 with the matrix size of choice.

## fastest PTHREAD-optimized
1. To run the fastest PTHREAD-optimized version as of now (32 cores, 4096x4096 matrix), run

	`gcc -DKERNEL -DKERNEL1 -DBARRIER_3 -O3 -m32 -msse -msse2 -funroll-loops -ffast-math -ftree-vectorize -DP_NUM=32 -DMATRIX_SIZE=4096 -DTHREADING2 ThreadForwardMatrix.c -lpthread -o fastest.exe -mtune=opteron -march=opteron`

	`./fastest.exe`

Replace -DP_NUM=32 with processor/core number
Replace -DMATRIX_SIZE=4096 with the matrix size of choice.

2. The second fastest is the dissemination barrier, which generally gives more stable results too

	`gcc -DKERNEL -DKERNEL1 -DBARRIER_4 -O3 -m32 -msse -msse2 -funroll-loops -ffast-math -ftree-vectorize -DP_NUM=32 -DMATRIX_SIZE=4096 -DTHREADING2 ThreadForwardMatrix.c -lpthread -o fastest.exe -mtune=opteron -march=opteron`

	`./fastest.exe`

Replace -DP_NUM=32 with processor/core number
Replace -DMATRIX_SIZE=4096 with the matrix size of choice.

## Validation and other scripts
1. To run verification test scripts, run

	`bash ./THREADtest.sh`

Inside the tests, the matrix size can also be changed (MPItest.sh only)

1. To run the fastest runtime scripts, run

	`bash ./THREADrun.sh`

Inside the scripts, the matrix size and/or the processor number can be changed