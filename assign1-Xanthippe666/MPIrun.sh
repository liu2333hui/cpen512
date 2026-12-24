N=4096
PROCESSOR_NUM=32

# #TEST PARAMETSRS
# N=8
# PROCESSOR_NUM=4
# -DPRINT

#TESTING 


# mpicc -msse -msse2 -funroll-loops -ffast-math -ftree-vectorize -DP_NUM=$PROCESSOR_NUM -DMATRIX_SIZE=$N -DMPI1 MPIforwardMatrix.c -o mpi.exe
# #-mtune=opteron -march=opteron
# mpirun -n $PROCESSOR_NUM ./mpi.exe

 mpicc -O2 -msse -msse2 -funroll-loops -ffast-math -ftree-vectorize -DP_NUM=$PROCESSOR_NUM -DMATRIX_SIZE=$N -DMPI2 MPIforwardMatrix.c -o mpi.exe -mtune=opteron -march=opteron
 echo *************************MPI2*************************
 mpirun -n $PROCESSOR_NUM ./mpi.exe

#mpicc -O3 -msse -msse2 -funroll-loops -ffast-math -ftree-vectorize -DP_NUM=$PROCESSOR_NUM -DMATRIX_SIZE=$N -DMPI3 MPIforwardMatrix.c -o mpi.exe
#-mtune=opteron -march=opteron
#echo *************************MPI3*************************
#mpirun -n $PROCESSOR_NUM ./mpi.exe

mpicc -O3 -msse -msse2 -funroll-loops -ffast-math -ftree-vectorize -DP_NUM=$PROCESSOR_NUM -DMATRIX_SIZE=$N -DMPI4 MPIforwardMatrix.c -o mpi.exe 
#-mtune=opteron -march=opteron
echo *************************MPI4*************************
mpirun -n $PROCESSOR_NUM ./mpi.exe

#gcc -O3 -m32 -msse -msse2 -funroll-loops -ffast-math -ftree-vectorize -DFLOAT -DOPT2  -DMATRIX_SIZE=$N forwardMatrix.c -o fastest.exe
# #-mtune=opteron -march=opteron
#echo *************************OPT 2*************************
#./fastest.exe


# gcc -O2 -m32 -msse -msse2 -funroll-loops -ffast-math -ftree-vectorize -DFLOAT -DOPT1  -DMATRIX_SIZE=$N forwardMatrix.c -o fastest.exe
# # #-mtune=opteron -march=opteron
# echo *************************OPT 1*************************
# ./fastest.exe


gcc -O2 -m32 -msse -msse2 -funroll-loops -ffast-math -ftree-vectorize -DFLOAT -DMATRIX_SIZE=$N forwardMatrix.c -o fastest.exe
# #-mtune=opteron -march=opteron
echo *************************VANILLA************************
#./fastest.exe



# gcc -O2 -m32 -msse -msse2 -funroll-loops -ffast-math -ftree-vectorize -DFLOAT -DTEST -DMATRIX_SIZE=$N forwardMatrix.c -o fastest.exe
# # #-mtune=opteron -march=opteron
# ./fastest.exe
# echo OPT new
