#TILESIZE=64
N=4096
PROCESSOR_NUM=32

# gcc -O3 -m32 -msse -msse2 -funroll-loops -ffast-math -ftree-vectorize -DTILE_SIZE=$TILESIZE -DP_NUM=$PROCESSOR_NUM -DMATRIX_SIZE=$N -DTHREADING2_1 ThreadForwardMatrix.c -lpthread -o fastest.exe
# #-mtune=opteron -march=opteron
# echo *************************THREAD 2 - pthread BARRIER *************************
# ./fastest.exe

gcc -DBARRIER_0 -O3 -m32 -msse -msse2 -funroll-loops -ffast-math -ftree-vectorize -DTILE_SIZE=$TILESIZE -DP_NUM=$PROCESSOR_NUM -DMATRIX_SIZE=$N -DTHREADING2 ThreadForwardMatrix.c -lpthread -o fastest.exe
#-mtune=opteron -march=opteron
echo *************************THREAD 2 - BARRIER 0 PTHREAD*************************
./fastest.exe

gcc -DBARRIER_1 -O3 -m32 -msse -msse2 -funroll-loops -ffast-math -ftree-vectorize -DTILE_SIZE=$TILESIZE -DP_NUM=$PROCESSOR_NUM -DMATRIX_SIZE=$N -DTHREADING2 ThreadForwardMatrix.c -lpthread -o fastest.exe
#-mtune=opteron -march=opteron
echo *************************THREAD 2 - BARRIER 1*************************
./fastest.exe

# gcc -DBARRIER_2 -O3 -m32 -msse -msse2 -funroll-loops -ffast-math -ftree-vectorize -DTILE_SIZE=$TILESIZE -DP_NUM=$PROCESSOR_NUM -DMATRIX_SIZE=$N -DTHREADING2 ThreadForwardMatrix.c -lpthread -o fastest.exe
# #-mtune=opteron -march=opteron
# echo *************************THREAD 2 - BARRIER 2*************************
# ./fastest.exe

gcc -DBARRIER_3 -O3 -m32 -msse -msse2 -funroll-loops -ffast-math -ftree-vectorize -DTILE_SIZE=$TILESIZE -DP_NUM=$PROCESSOR_NUM -DMATRIX_SIZE=$N -DTHREADING2 ThreadForwardMatrix.c -lpthread -o fastest.exe
#-mtune=opteron -march=opteron
echo *************************THREAD 2 - BARRIER 3*************************
./fastest.exe

gcc -DBARRIER_4 -O3 -m32 -msse -msse2 -funroll-loops -ffast-math -ftree-vectorize -DTILE_SIZE=$TILESIZE -DP_NUM=$PROCESSOR_NUM -DMATRIX_SIZE=$N -DTHREADING2 ThreadForwardMatrix.c -lpthread -o fastest.exe
#-mtune=opteron -march=opteron
echo *************************THREAD 2 - BARRIER 4*************************
./fastest.exe

gcc -O3 -m32 -msse -msse2 -funroll-loops -ffast-math -ftree-vectorize -DTILE_SIZE=$TILESIZE -DP_NUM=$PROCESSOR_NUM -DMATRIX_SIZE=$N -DTHREADING3 ThreadForwardMatrix.c -lpthread -o fastest.exe
#-mtune=opteron -march=opteron
echo *************************THREAD 3*************************
./fastest.exe

# no OPT
gcc -O2 -m32 -msse -msse2 -funroll-loops -ffast-math -ftree-vectorize -DFLOAT -DOPT3  -DMATRIX_SIZE=$N forwardMatrix.c -o fastest.exe
# #-mtune=opteron -march=opteron
echo *************************OPT new*************************
./fastest.exe



