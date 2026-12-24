N=4096
# -DPRINT
#FLAG="-DTEST"
#-DTEST"

#gcc $FLAG -O3 -m32 -msse -msse2 -funroll-loops -ffast-math -ftree-vectorize -DMATRIX_SIZE=$N -DOPT2 forwardMatrix.c -o fastest.exe -mtune=opteron -march=opteron
#./fastest.exe
#echo OPT2


gcc -DFLOAT -O3 -m32 -msse -msse2 -funroll-loops -ffast-math -ftree-vectorize -DMATRIX_SIZE=4096 -DOPT2 forwardMatrix.c -o fastest.exe -mtune=opteron -march=opteron
./fastest.exe

