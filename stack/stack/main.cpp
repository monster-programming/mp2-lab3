#include "Postfix.h"
#include "Calc.h"

int main() {
	string expr = "1  - 2 * (-3    + 4)^2";
	Postfix pf;
	Calc calc;
	try {
		pf.check(expr);
		vector<string> tokens = pf.parse(expr);
		vector<string> postfix = pf.toPostfix(tokens);
		for (const string& token : postfix) {
			printf("%s ", token.c_str());
		}
		printf("\n");

		printf("Result: %f\n", calc.calc(postfix));
	}
	catch (int err) {
		printf("Error: %d\n", err);
	}
}