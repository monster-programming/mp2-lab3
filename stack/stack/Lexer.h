#pragma once
#include "DFA.h"
#include <string>

using namespace std;

class Lexer {
	DFA dfa;
	string str_parens;

	void analyze_parens();

public:
	void analyze(string str);
};