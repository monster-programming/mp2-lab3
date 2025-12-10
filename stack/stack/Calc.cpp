#include "Calc.h"
#include "stack.h"

double Calc::calc(vector<string> str) {
	stack<double> res(str.size());

	for (string s : str) {
		if (isdigit(s[0])) res.push(stod(s));
		else {
			double b = res.pop();
			double a = res.pop();
			if (s == "+") res.push(a + b);
			else if (s == "-") res.push(a - b);
			else if (s == "*") res.push(a * b);
			else if (s == "/") res.push(a / b);
			else if (s == "^") res.push(pow(a, b));
		}
	}

	return res.pop();
}