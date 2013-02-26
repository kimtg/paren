all: paren

paren: paren.cpp
	g++ -std=c++0x -Wall -O3 -o paren paren.cpp

clean:
	rm -f paren

