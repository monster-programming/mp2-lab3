#pragma once
#include <string>
#include <vector>

using namespace std;

class Postfix {

	int checkPriority(string op);
	bool isRightAssociative(const string& op);
public:

	void check(string& str);
	vector<string> parse(string& str);
	vector<string> toPostfix(vector<string>& tokens);
};