# assign5-OpenCL acceleration of matrix multiply.

One optimized CPU version and Three versions of OpenCL kernels are written to implement matrix multiply. 

The CPU version is optimized to its greatest extend by using SIMD instructions, loop-unrolling, and loop transformations. The first OpenCL version is written in the most naive way possible: a thread or task is created and is used to compute each and every entry of the final output matrix. The second OpenCL version tiles the input matrices by blocks and puts the data into shared-memory, thereby increasing data locality. Since allocation of shared memory is done by multiple threads, synchronization barriers are necessary when moving on to the next tile for a given local work unit. The third OpenCL version not only tiles the input matrices but also distributes more work to each thread, thereby better utilizing the shared memory.

It is compiled in Visual Studio 2017, and the pre-compiled windows executable is found in ./build/src/oclMatrixVecMul/dao.exe

For more details, refer to the pdf report.
