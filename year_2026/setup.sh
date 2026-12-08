mkdir day_$1
cd day_$1
touch main.cpp
mkdir examples
touch examples/ex1.txt
touch input.txt
echo "main: main.cpp
	g++ main.cpp -o main" > makefile