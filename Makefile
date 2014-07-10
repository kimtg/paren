paren: paren.cpp libparen.cpp libparen.h
	g++ -std=c++11 -s -Wall -O3 -static -o paren paren.cpp libparen.cpp

run: paren
	./paren

clean:
	rm -f paren
