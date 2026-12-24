/usr/local/cuda-10.1/bin/nvcc -O3 -maxrregcount=0 -ftz=true -prec-div=false  kernel0_2.cu -o run.exe
./run.exe
