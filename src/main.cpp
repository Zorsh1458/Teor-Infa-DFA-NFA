#include <iostream>
#include "FA_impl.hpp"

int main()
{
	NFA aboba;
	aboba.load("DFA.txt");
	std::cout << aboba.compute("001") << std::endl;
	std::cout << aboba.compute("01011101") << std::endl;
	std::cout << aboba.compute("1100001") << std::endl;
	std::cout << aboba.compute("10001") << std::endl;
	return 0;
}