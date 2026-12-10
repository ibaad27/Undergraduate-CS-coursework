CXXFLAGS = -Wall -Werror -std=c++11

project4: project4.o
	g++ $(CXXFLAGS) -o project4 project4.o

project4.o: project4.cpp
	g++ $(CXXFLAGS) -c project4.cpp

clean:
	rm -f *.o project4