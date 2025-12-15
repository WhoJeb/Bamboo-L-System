# gcc src/main.cpp -Wall -o test

EXE="bamboo"

cmake .

make

./$EXE
