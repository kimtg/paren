all: paren

paren: paren.cpp libparen.cpp libparen.h
	g++ -s -Wall -O3 -o paren paren.cpp libparen.cpp

clean:
	rm -f paren paren.exe
