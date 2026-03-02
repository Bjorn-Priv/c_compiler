GXX = g++
WARN = -Wall -Wextra -Wshadow -Wconversion -Wold-style-cast -Wnon-virtual-dtor -Wpedantic -O3 -march=native -flto

all: main 

main : main.cc build/lexerPP.o build/lexerC.o
	@$(GXX) $(WARN) -o ABCcom $^ 

build/lexerC.o: src/lexerC.cc
	$(GXX) $(WARN) -c $< -o $@

build/lexerPP.o: src/lexerPP.cc
	$(GXX) $(WARN) -c $< -o $@

clean : 
	@rm -f ABCcom *.o
	@rm -f build/*.o

