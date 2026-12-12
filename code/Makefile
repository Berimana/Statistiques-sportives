CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -MMD -MP
SRC      = $(wildcard *.cpp)
OBJ      = $(SRC:.cpp=.o)
EXEC     = programme

all: $(EXEC)

$(EXEC): $(OBJ)
	$(CXX) $(CXXFLAGS) $^ -o $@

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: all
	./$(EXEC)

clean:
	rm -f $(OBJ) $(OBJ:.o=.d) $(EXEC)

-include $(OBJ:.o=.d)

.PHONY: all run clean
