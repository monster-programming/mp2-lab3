#pragma once
#include "Lexer.h"
#include <vector>

class Postfix {
	Lexer lexer;

	int checkPriority(string op);
	bool isRightAssociative(const string& op);

	vector<string> parse(string str);
public:
	vector<string> toPostfix(string str);
};