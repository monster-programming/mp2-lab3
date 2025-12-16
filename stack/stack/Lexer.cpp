#include "Lexer.h"
#include "Stack.h"
#include <iostream>

void Lexer::analyze(string str) {
	STATE state = start;

	for (char s : str) {
		state = dfa.move(state, s);

		if (state == err) {
			throw exception("error in string");
		}

		if (s == '(' || s == ')') str_parens += s;
	}

	if (state == after_op || state == err) {
		throw exception("the end of the line is incorrect");
	}

	analyze_parens();
}

void Lexer::analyze_parens() {
	stack<int> paren(str_parens.size());

	for (int i = 0; i < str_parens.size(); i++) {
		if (str_parens[i] == '(') {
			paren.push(i);
		}
		else {
			try {
				paren.pop();
			}
			catch (exception e) {
				throw exception("parens is not correct");
			}
		}
	}

	if (!paren.isEmpty()) throw exception("parens is not correct");
}