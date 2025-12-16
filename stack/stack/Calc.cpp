#include "Calc.h"
#include "Stack.h"
#include <iostream>

double Calc::calc(string str) {
	try {
		vector<string> input = pf.toPostfix(str);
		stack<double> res(str.size());

		for (string s : input) {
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
	catch (exception e) {
		cout << "Error " << e.what();
		cout << endl;
		return 0;
	}
}