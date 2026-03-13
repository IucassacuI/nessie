#include <cstdio>
#include <clocale>
#include "ines.hpp"

int main(int argc, char **argv){
	if(argc < 1){
		std::puts("Forneça a ROM.");
		return 1;
	}

	std::setlocale(LC_ALL, "");

	iNES bin = iNES(argv[1]);

	bin.info();

	return 0;
}
