#include <iostream>

int main() {
	int a = 2;
	int& ref = a;
	ref *= 2;
	std::cout << ref;
	return 0;
}