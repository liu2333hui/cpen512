####################################
N=4096 #Matrix size
PROCESSOR_NUM=32 #core number
####################################

mpicc -O3 -msse -msse2 -funroll-loops -ffast-math -ftree-vectorize -DP_NUM=$PROCESSOR_NUM -DMATRIX_SIZE=$N -DMPI4 MPIforwardMatrix.c -o mpi.exe -mtune=opteron -march=opteron
echo *************************MPI4*************************
mpirun -n $PROCESSOR_NUM ./mpi.exe
