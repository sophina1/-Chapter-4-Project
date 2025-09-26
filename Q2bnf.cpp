// Q2 PARSER

#include "Q2bnf.h"
#include <iostream>
using namespace std;

void S() {
    parseA();
    if (nextToken == C) {
        parseC();
        parseB();
    } else if (nextToken == B) {
        errMsg("c expected, found " + lexeme);
        parseB();
    }
}

void parseA() {
    if (nextToken == A) {
        lex();
        parseA();
    } else if (nextToken == B || nextToken == C || nextToken == ENDFILE) return;
    else {
        errMsg("a expected, found " + lexeme);
        lex();
    }
}

void parseB() {
    if (nextToken == B) {
        lex();
        parseB();
    } else if (nextToken == A || nextToken == C || nextToken == ENDFILE) return;
    else {
        errMsg("b expected, found " + lexeme);
        lex();
    }
}

void parseC() {
    if (nextToken == C) lex();
    else {
        errMsg("c expected, found " + lexeme);
        lex();
    }
}