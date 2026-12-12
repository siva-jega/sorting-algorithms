CXX      = g++
CXXFLAGS = -g -Wall -std=c++17
PROGRAMS = bubblesort mergesort findlargest compare_arg

all: $(PROGRAMS)

%: %.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

run: all
	@for p in $(PROGRAMS); do echo "== $$p"; ./$$p; done

clean:
	rm -f $(PROGRAMS) *.o

.PHONY: all run clean
