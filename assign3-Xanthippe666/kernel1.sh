MATRIX_SIZE=4096
BLOCK_X=1
BLOCK_Y=512
/usr/local/cuda-10.1/bin/nvcc -DBLOCK_X=$BLOCK_X -DBLOCK_Y=$BLOCK_Y -DMATRIX_SIZE=$MATRIX_SIZE -O3 -ftz=true -prec-div=false kernel1_1.cu -o kernel1_1.exe
./kernel1_1.exe
