CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2
TARGET   = tournament
SRCS     = main.cpp team.cpp tournament_db.cpp
OBJS     = $(SRCS:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c -o $@ $<

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean
