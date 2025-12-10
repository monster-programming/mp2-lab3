#pragma once

enum State {
    START,         //0
    IN_NUMBER,     //1
    AFTER_NUMBER,  //2
    AFTER_OP,      //3
    ERR            //4
};

enum CharClass {
    DIGIT,      //0
    OP_PLUS,    //1
    OP_MINUS,   //2
    OP_MULDIV,  //3
    OP_POW,     //4
    LPAREN,     //5
    RPAREN,     //6
    SPACE,      //7
    OTHER       //8
};

bool isDigit(char c);

bool isOperator(char c);

CharClass getCharClass(char c);
