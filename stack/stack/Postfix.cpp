#include "Postfix.h"
#include "Stack.h"

int Postfix::checkPriority(string op) {
    if (op == "+" || op == "-") return 1;
    if (op == "*" || op == "/") return 2;
    if (op == "^") return 3;
    return 0;
}

bool Postfix::isRightAssociative(const string& op) {
    return op == "^";
}

bool isOperator(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/' || c == '^';
}


vector<string> Postfix::parse(string str) {
    try {
        lexer.analyze(str);
    }
    catch (exception e) {
        throw e;
    }
    vector<string> output;
    string number;

    lexer.analyze(str);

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

vector<string> Postfix::toPostfix(string str) {
    vector<string> tokens = parse(str);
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
        if (op_stack.top() == "(")
            throw exception("mismatched parentheses");
        output.push_back(op_stack.pop());
    }

    if (output.empty()) {
        throw exception("the expression is empty");
    }

    return output;
}