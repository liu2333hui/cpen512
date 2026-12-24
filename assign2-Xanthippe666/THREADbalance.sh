#TILESIZE=64
N=2048
PROCESSOR_NUM=8


gcc -DNO_BALANCE -DBARRIER_0 -O3 -m32 -msse -msse2 -funroll-loops -ffast-math -ftree-vectorize -DTILE_SIZE=$TILESIZE -DP_NUM=$PROCESSOR_NUM -DMATRIX_SIZE=$N -DTHREADING2 ThreadForwardMatrix.c -lpthread -o fastest.exe
#-mtune=opteron -march=opteron
echo *************************THREAD 2 - BARRIER 0 - attempt at balance*************************
./fastest.exe

gcc -DBALANCE -DBARRIER_0 -O3 -m32 -msse -msse2 -funroll-loops -ffast-math -ftree-vectorize -DTILE_SIZE=$TILESIZE -DP_NUM=$PROCESSOR_NUM -DMATRIX_SIZE=$N -DTHREADING2 ThreadForwardMatrix.c -lpthread -o fastest.exe
#-mtune=opteron -march=opteron
echo *************************THREAD 2 - BARRIER 0 - no attempt at balance*************************
./fastest.exe

gcc -DBALANCE -DBARRIER_0 -O3 -m32 -msse -msse2 -funroll-loops -ffast-math -ftree-vectorize -DTILE_SIZE=$TILESIZE -DP_NUM=$PROCESSOR_NUM -DMATRIX_SIZE=$N -DTHREADING3 ThreadForwardMatrix.c -lpthread -o fastest.exe
#-mtune=opteron -march=opteron
echo *************************THREAD 3 - BARRIER 0 *************************
./fastest.exe