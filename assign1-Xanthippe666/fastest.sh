##########################
N=32 #MATRIX SIZE
#######################

gcc -O2 -m32 -msse -msse2 -funroll-loops -ffast-math -ftree-vectorize -DMATRIX_SIZE=$N -DOPT0 forwardMatrix.c -o fastest.exe -mtune=opteron -march=opteron
./fastest.exe
echo OPT0

gcc -O3 -m32 -msse -msse2 -funroll-loops -ffast-math -ftree-vectorize -DMATRIX_SIZE=$N -DOPT1 forwardMatrix.c -o fastest.exe -mtune=opteron -march=opteron
./fastest.exe
echo OPT1

gcc -O3 -m32 -msse -msse2 -funroll-loops -ffast-math -ftree-vectorize -DMATRIX_SIZE=$N -DOPT2 forwardMatrix.c -o fastest.exe -mtune=opteron -march=opteron
./fastest.exe
echo OPT2

gcc -O3 -m32 -msse -msse2 -funroll-loops -ffast-math -ftree-vectorize -DMATRIX_SIZE=$N -DOPT3 forwardMatrix.c -o fastest.exe -mtune=opteron -march=opteron
./fastest.exe
echo OPT3
