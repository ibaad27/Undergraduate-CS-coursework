CXXFLAGS = -Wall -Werror -std=c++11

project2: project2.o
	g++ $(CXXFLAGS) -o project2 project2.o

project2.o: project2.cpp
	g++ $(CXXFLAGS) -c project2.cpp

clean:
	rm -f *.o project2