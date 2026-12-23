CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Wpedantic
SRC = $(wildcard *.cpp)
OBJ = $(SRC:.cpp=.o)

gestion_parc: $(OBJ)
	$(CXX) $(OBJ) -o $@

%.o: %.cpp $(wildcard *.h)
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) gestion_parc
