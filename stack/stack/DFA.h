#pragma once

enum STATE {
	start,
	in_number,
	after_number,
	after_op,
	err
};

enum CharClass {
	digit,
	op_pmd,
	op_m,
	op_pow,
	paren,
	space,
	other
};

bool isDigit(char c);

class DFA {
	STATE table[4][7] = {
		{in_number, err, in_number, err, start, start, err},
		{in_number, after_op, after_op, after_op, after_number, after_number, err},
		{err, after_op, after_op, after_op, after_number, after_number, err},
		{in_number, err, err, err, start, after_op, err},
	};

	CharClass getCharClass(char c);

public:
	STATE move(STATE, char c);
};