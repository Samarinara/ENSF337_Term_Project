CXX ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -pedantic

SRCS = main.cpp Airline.cpp Flight.cpp Passenger.cpp FileRecordIO.cpp
OBJS = $(SRCS:.cpp=.o)

project: $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $<

main.o: main.cpp Airline.h Flight.h Passenger.h
Airline.o: Airline.cpp Airline.h Flight.h Passenger.h FileRecordIO.h
Flight.o: Flight.cpp Flight.h Passenger.h
Passenger.o: Passenger.cpp Passenger.h
FileRecordIO.o: FileRecordIO.cpp FileRecordIO.h

clean:
	rm -f project $(OBJS)

.PHONY: clean
