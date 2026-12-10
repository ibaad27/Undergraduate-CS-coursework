CXXFLAGS = -Wall -Werror -std=c++11

project1: project1.o
	g++ $(CXXFLAGS) -o project1 project1.o

project1.o: project1.cpp
	g++ $(CXXFLAGS) -c project1.cpp

clean:
	rm -f *.o project1