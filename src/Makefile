../run/planetary_motion_simulation : main.o parse.o
	g++-16 -std=c++26 main.o parse.o -o ../run/planetary_motion_simulation

main.o : main.cpp
	g++-16 -std=c++26 -c main.cpp

parse.o : parse.cpp
	g++-16 -std=c++26 -c parse.cpp

clean:
	rm -f *.o
	rm -f ../run/planetary_motion_simulation
	