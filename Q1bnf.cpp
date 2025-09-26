// Q1 PARSER

#include "Q1bnf.h"
#include <iostream>
using namespace std;

// <expr> → <term> { (+|-) <term> }
void expr() {
    term();
    while (nextToken == ADD_OP || nextToken == SUB_OP) {
        lex();
        term();
    }
}

// <term> → <factor> { (*|/) <factor> }
void term() {
    factor();
    while (nextToken == MUL_OP || nextToken == DIV_OP) {
        lex();
        factor();
    }
}

// <factor> → <var> | <int_literal> | ( <expr> )
void factor() {
    if (nextToken == VAR || nextToken == INT_LIT) {
        lex();
    } else if (nextToken == LEFT_PAREN) {
        lex();
        expr();
        if (nextToken == RIGHT_PAREN) lex();
        else errMsg("Right parenthesis expected, found " + lexeme);
    } else errMsg("Expected var, integer literal, or '(', found " + lexeme);
}

// <assign> → <identifier> = <expr>
void assign() {
    if (nextToken == VAR) {
        if (!search_symbol(lexeme)) {
            errMsg("Undefined variable " + lexeme);
        }
        lex();
        if (nextToken == ASSIGN_OP) {
            lex();
            expr();
        } else errMsg("Equal sign expected, found " + lexeme);
    }
    else errMsg("Variable expected, found " + lexeme);
}

// Helper to initialize a variable
void initializeVar() {
    string varName = lexeme;
    lex();
    if (nextToken == ASSIGN_OP) {
        lex();
        if (nextToken == INT_LIT) {
            int value = atoi(lexeme.c_str());
            add_symbol(varName, value);
            lex();
        } else errMsg("Integer initialization expected, found " + lexeme);
    } else add_symbol(varName, 0);
}

// <intVar> → <var> { , <var> }
void intVar() {
    if (nextToken == VAR) {
        while (nextToken == VAR) {
            initializeVar();
            if (nextToken == COMMA) lex();
            else break;
        }
    } else errMsg("Variable expected, found " + lexeme); 
}

// <declaration> → int <intVar>
void declaration() {
    lex();
    intVar();
}

// <stmt> → <declaration> | <assign>
void stmt() {
    if (nextToken == INT_KEYWORD) declaration();
    else if (nextToken == VAR) assign();
    else if (nextToken == ENDFILE) return;
    else {
        errMsg("Unexpected token, skipping: " + lexeme);
        while (nextToken != VAR && nextToken != INT_KEYWORD && nextToken != ENDFILE) {
        lex();
        }
    }
}