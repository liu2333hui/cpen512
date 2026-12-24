
TILESIZE=64
N=8
PROCESSOR_NUM=2



gcc -DBARRIER_4 -msse -msse2 -funroll-loops -ffast-math -ftree-vectorize -DTEST -DTILE_SIZE=$TILESIZE -DP_NUM=$PROCESSOR_NUM -DMATRIX_SIZE=$N -DTHREADING2 ThreadForwardMatrix.c -lpthread -o fastest.exe
#-mtune=opteron -march=opteron
echo *************************THREAD 2*************************
./fastest.exe

gcc -msse -msse2 -funroll-loops -ffast-math -ftree-vectorize -DTEST -DTILE_SIZE=$TILESIZE -DP_NUM=$PROCESSOR_NUM -DMATRIX_SIZE=$N -DTHREADING3 ThreadForwardMatrix.c -lpthread -o fastest.exe
#-mtune=opteron -march=opteron
echo *************************THREAD 3*************************
./fastest.exe


# no OPT
gcc -O2 -m32 -msse -msse2 -funroll-loops -ffast-math -ftree-vectorize -DFLOAT -DTEST -DOPT3  -DMATRIX_SIZE=$N forwardMatrix.c -o fastest.exe
# #-mtune=opteron -march=opteron
echo *************************OPT new*************************
./fastest.exe



