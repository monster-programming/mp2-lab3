#include "Postfix.h"
#include "stack.h"


enum State {
    START,
    IN_NUMBER,
    AFTER_NUMBER,
    AFTER_OP,
    ERR
};

enum CharClass {
    DIGIT,
    OP_PLUS,
    OP_MINUS,
    OP_MULDIV,
    OP_POW,
    LPAREN,
    RPAREN,
    SPACE,
    OTHER
};

bool isDigit(char c) {
    return c >= '0' && c <= '9';
}

bool isOperator(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/' || c == '^';
}

CharClass getCharClass(char c) {
    if (isDigit((unsigned char)c)) return DIGIT;
    if (c == '+') return OP_PLUS;
    if (c == '-') return OP_MINUS;
    if (c == '*' || c == '/') return OP_MULDIV;
    if (c == '^') return OP_POW;
    if (c == '(') return LPAREN;
    if (c == ')') return RPAREN;
    if (c == ' ') return SPACE;
    return OTHER;
}

State table[5][9] = {
    { IN_NUMBER, ERR, IN_NUMBER, ERR, ERR, START, ERR, START, ERR },

    { IN_NUMBER, AFTER_OP, AFTER_OP, AFTER_OP, AFTER_OP , ERR, AFTER_NUMBER, IN_NUMBER, ERR },

    { ERR, AFTER_OP, AFTER_OP, AFTER_OP, AFTER_OP, ERR, AFTER_NUMBER, AFTER_NUMBER, ERR},

    { IN_NUMBER, ERR, ERR, ERR, ERR ,START, ERR, AFTER_OP, ERR },

    { ERR, ERR, ERR, ERR, ERR , ERR, ERR, ERR, ERR }
};

int Postfix::checkPriority(string op) {
    if (op == "+" || op == "-") return 1;
    if (op == "*" || op == "/") return 2;
    if (op == "^") return 3;
	return 0;
}

bool Postfix::isRightAssociative(const string& op) {
    return op == "^";
}

void Postfix::check(string& str) {
    State state = START;
    stack<int> paren_stack(str.size());

    for (size_t i = 0; i < str.size(); i++) {
        char c = str[i];
        CharClass cc = getCharClass(c);

        state = table[state][cc];

        if (state == ERR)
            throw - 1; 

        if (cc == LPAREN) {
            paren_stack.push(i);
        }

        else if (cc == RPAREN) {

            if (paren_stack.isEmpty())
                throw - 2; 

            paren_stack.pop();
        }
    }

    
    if (state != AFTER_NUMBER && state != IN_NUMBER)
        throw - 1; 

    if (!paren_stack.isEmpty())
        throw - 3;
}


vector<string> Postfix::parse(string& str) {
	vector<string> output;
	string number;

    for (size_t i = 0; i < str.size(); i++) {
        char c = str[i];

        if (c == ' ') continue;

        if (isDigit(c)) {
            number += c;
        }
        else {
            if (!number.empty()) {
                output.push_back(number);
                number.clear();
            }
            if (c == '-') {
                bool unary = false;
                if (output.empty() || output.back() == "(") unary = true;
                
                if (unary) output.push_back("0");
            }
            
            output.push_back(string(1, c));

        }
	}

    if (!number.empty())
        output.push_back(number);

	return output;
}

vector<string> Postfix::toPostfix(vector<string>& tokens) {
    vector<string> output;
	stack<string> op_stack(tokens.size());

    for (size_t i = 0; i < tokens.size(); i++) {
        string token = tokens[i];
        
        if (isDigit(token[0])) output.push_back(token);

        else if (token == "(") {
			op_stack.push(token);
        }
        else if (token == ")") {
            while (!op_stack.isEmpty() && op_stack.top() != "(") {
				output.push_back(op_stack.pop());
            }

            if (!op_stack.isEmpty() && op_stack.top() == "(") {
				op_stack.pop();
            }
        }

        
        else if (isOperator(token[0])) {
            while (!op_stack.isEmpty() && isOperator(op_stack.top()[0])) {
                string topOp = op_stack.top();

                int topPriority = checkPriority(topOp);
                int tokenPriority = checkPriority(token);

                if (isRightAssociative(token) && topPriority > tokenPriority ||
                    (topPriority >= tokenPriority && !isRightAssociative(token))) {
					output.push_back(op_stack.pop());
                }
                else {
                    break;
				}
            }
			op_stack.push(token);
        }
	}

    while (!op_stack.isEmpty()) {
		output.push_back(op_stack.pop());
    }

    return output;
}