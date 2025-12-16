#include "Calc.h"
#include <iostream>


int main() {
	Calc calc;
	string in = "(5 + 2)";

	cout << calc.calc(in);
}