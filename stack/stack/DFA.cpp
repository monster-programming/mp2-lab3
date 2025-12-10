#include "DFA.h"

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

bool isDigit(char c) {
    return c >= '0' && c <= '9';
}

bool isOperator(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/' || c == '^';
}

