
# test 0 - vanilla
gcc -DTEST forwardMatrix.c -DOPT0 -o "./test.exe"
./test.exe
# test 1 - optimization 1
gcc -DTEST -DOPT1 forwardMatrix.c -o "./test.exe"
./test.exe
# test 2 - optimization 2
gcc -DTEST -DOPT2 forwardMatrix.c -o "./test.exe"
./test.exe
# test 3 - optimization 3
gcc -DTEST -DOPT3 forwardMatrix.c -o "./test.exe"
./test.exe