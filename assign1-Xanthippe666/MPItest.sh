####################################
N=8 #Matrix size
PROCESSOR_NUM=4 #core number
####################################

mpicc -msse -msse2 -funroll-loops -ffast-math -ftree-vectorize -DTEST -DP_NUM=$PROCESSOR_NUM -DMATRIX_SIZE=$N -DMPI2 MPIforwardMatrix.c -o mpi.exe -mtune=opteron -march=opteron
echo *************************MPI2*************************
mpirun -n $PROCESSOR_NUM ./mpi.exe

mpicc -msse -msse2 -funroll-loops -ffast-math -ftree-vectorize -DTEST -DP_NUM=$PROCESSOR_NUM -DMATRIX_SIZE=$N -DMPI3 MPIforwardMatrix.c -o mpi.exe -mtune=opteron -march=opteron
echo *************************MPI3*************************
mpirun -n $PROCESSOR_NUM ./mpi.exe

mpicc -msse -msse2 -funroll-loops -ffast-math -ftree-vectorize -DTEST -DP_NUM=$PROCESSOR_NUM -DMATRIX_SIZE=$N -DMPI4 MPIforwardMatrix.c -o mpi.exe -mtune=opteron -march=opteron
echo *************************MPI4*************************
mpirun -n $PROCESSOR_NUM ./mpi.exe

gcc -O2 -m32 -msse -msse2 -funroll-loops -ffast-math -ftree-vectorize -DTEST -DOPT3  -DMATRIX_SIZE=$N forwardMatrix.c -o fastest.exe -mtune=opteron -march=opteron
echo *************************OPT 3*************************
./fastest.exe
