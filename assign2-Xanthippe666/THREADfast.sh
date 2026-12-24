TILESIZE=64
N=4096
PROCESSOR_NUM=32

gcc -DKERNEL -DKERNEL1 -DBARRIER_4 -O3 -m32 -msse -msse2 -funroll-loops -ffast-math -ftree-vectorize -DTILE_SIZE=$TILESIZE -DP_NUM=$PROCESSOR_NUM -DMATRIX_SIZE=$N -DTHREADING2 ThreadForwardMatrix.c -lpthread -o fastest.exe
#-mtune=opteron -march=opteron
echo *************************THREAD 2 - BARRIER 4 - KERNEL1*************************
./fastest.exe

gcc -DKERNEL -DKERNEL1 -DBARRIER_3 -O3 -m32 -msse -msse2 -funroll-loops -ffast-math -ftree-vectorize -DTILE_SIZE=$TILESIZE -DP_NUM=$PROCESSOR_NUM -DMATRIX_SIZE=$N -DTHREADING2 ThreadForwardMatrix.c -lpthread -o fastest.exe
#-mtune=opteron -march=opteron
echo *************************THREAD 2 - BARRIER 3 - KERNEL1*************************
./fastest.exe


gcc -DKERNEL -DKERNEL2 -DBARRIER_3 -O3 -m32 -msse -msse2 -funroll-loops -ffast-math -ftree-vectorize -DTILE_SIZE=$TILESIZE -DP_NUM=$PROCESSOR_NUM -DMATRIX_SIZE=$N -DTHREADING2 ThreadForwardMatrix.c -lpthread -o fastest.exe
#-mtune=opteron -march=opteron
echo *************************THREAD 2 - BARRIER 3 - KERNEL2*************************
./fastest.exe


gcc -DKERNEL -DKERNEL3 -DBARRIER_3 -O3 -m32 -msse -msse2 -funroll-loops -ffast-math -ftree-vectorize -DTILE_SIZE=$TILESIZE -DP_NUM=$PROCESSOR_NUM -DMATRIX_SIZE=$N -DTHREADING2 ThreadForwardMatrix.c -lpthread -o fastest.exe
#-mtune=opteron -march=opteron
echo *************************THREAD 2 - BARRIER 3 - KERNEL3*************************
./fastest.exe

gcc -DKERNEL -DKERNEL4 -DBARRIER_3 -O3 -m32 -msse -msse2 -funroll-loops -ffast-math -ftree-vectorize -DTILE_SIZE=$TILESIZE -DP_NUM=$PROCESSOR_NUM -DMATRIX_SIZE=$N -DTHREADING2 ThreadForwardMatrix.c -lpthread -o fastest.exe
#-mtune=opteron -march=opteron
echo *************************THREAD 2 - BARRIER 3 - KERNEL4*************************
./fastest.exe

gcc -DKERNEL -DKERNEL5 -DBARRIER_3 -O3 -m32 -msse -msse2 -funroll-loops -ffast-math -ftree-vectorize -DTILE_SIZE=$TILESIZE -DP_NUM=$PROCESSOR_NUM -DMATRIX_SIZE=$N -DTHREADING2 ThreadForwardMatrix.c -lpthread -o fastest.exe
#-mtune=opteron -march=opteron
echo *************************THREAD 2 - BARRIER 3 - KERNEL5*************************
./fastest.exe