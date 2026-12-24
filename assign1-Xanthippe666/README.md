# CPEN 512 Assignment - OpenMPI to parallelize Forward Matrix Elimination

JAY ZHE-AN MOK

53921268

## Introduction

The source code for the CPU-optimized code is in "forwardMatrix.c". There are three optimization versions, OPT1, OPT2, OPT3.

The source code for the MPI-optimized code is in "MPIforwardMatrix.c". There are three
optimization versions, MPI2 (poor load balancing), MPI3 (load balancing), 
MPI4 (further optimization of MPI)

## fastest CPU-optimized
1. to run the fastest CPU-optimized version as of now (4096x4096 matrix), run
	
	`gcc -DFLOAT -O3 -m32 -msse -msse2 -funroll-loops -ffast-math -ftree-vectorize -DMATRIX_SIZE=4096 -DOPT3 forwardMatrix.c -o fastest.exe -mtune=opteron -march=opteron`
	
	`./fastest.exe`

Replace -DMATRIX_SIZE=4096 with the matrix size of choice.


## fastest MPI-optimized
2. To run the fastest MPI-optimized version as of now (32 cores, 4096x4096 matrix), run

	`mpicc -O3 -msse -msse2 -funroll-loops -ffast-math -ftree-vectorize -DP_NUM=32 -DMATRIX_SIZE=128 -DMPI4 MPIforwardMatrix.c -o mpi.exe -mtune=opteron -march=opteron`

	`mpirun -n 32 ./mpi.exe`

Replace -DP_NUM=32 with processor/core number, "mpirun -n 32" with the processor/core number.
Replace -DMATRIX_SIZE=4096 with the matrix size of choice.


## Validation and other scripts
3. To run verification test scripts, run

	`bash ./MPItest.sh`

	`bash ./tests.sh`

Inside the tests, the matrix size can also be changed (MPItest.sh only)

4. To run the fastest runtime scripts, run

	`bash ./MPIfast.sh`

	`bash ./fastest.sh`

Inside the scripts, the matrix size and/or the processor number can be changed
