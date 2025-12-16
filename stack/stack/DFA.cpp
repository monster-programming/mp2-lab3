#include "DFA.h"

bool isDigit(char c) {
    return c >= '0' && c <= '9';
}

CharClass DFA::getCharClass(char c) {
    if (isDigit((unsigned char)c)) return digit;
    if (c == '+') return op_pmd;
    if (c == '-') return op_m;
    if (c == '*' || c == '/') return op_pmd;
    if (c == '^') return op_pow;
    if (c == '(') return paren;
    if (c == ')') return paren;
    if (c == ' ') return space;
    return other;
}

STATE DFA::move(STATE state, char c) {
    CharClass cc = getCharClass(c);
    return table[state][cc];
}