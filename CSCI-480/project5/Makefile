CXXFLAGS = -Wall -Werror -std=c++11 -pthread

all: project5 project5_p2

project5: project5.o
	g++ $(CXXFLAGS) -o project5 project5.o

project5.o: project5.cpp
	g++ $(CXXFLAGS) -c project5.cpp

project5_p2: project5_p2.o
	g++ $(CXXFLAGS) -o project5_p2 project5_p2.o

project5_p2.o: project5_p2.cpp
	g++ $(CXXFLAGS) -c project5_p2.cpp

clean:
	rm -f *.o project5 project5_p2