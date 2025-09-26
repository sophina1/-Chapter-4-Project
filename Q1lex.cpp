// Q1 Tokenizer
#include "Q1bnf.h"
#include <iostream>
#include <cctype>
using namespace std;

char getChar() {
    char c = infp.get();
    if (c == '\n') line++;
    return c;
}

char getNonSpaceChar() {
    while (isspace(nextChar)) nextChar = getChar();
    return nextChar;
}



void addChar(char c) {
    lexeme += c;
    if (lexeme.length() > MAX_SIZE - 1) {
        cout << "ERROR: lexeme too long\n";
        errors++;
    }
}

Tokens lookupKeyword(string lx) {
    return (lx == "int") ? INT_KEYWORD : VAR;
}

Tokens lookupOp(string lx) {
    if (lx == "(") return LEFT_PAREN;
    if (lx == ")") return RIGHT_PAREN;
    if (lx == "+") return ADD_OP;
    if (lx == "-") return SUB_OP;
    if (lx == "*") return MUL_OP;
    if (lx == "/") return DIV_OP;
    if (lx == "=") return ASSIGN_OP;
    if (lx == ",") return COMMA;
    //if (lx == "a") return A;
    //if (lx == "b") return B;
    //if (lx == "c") return C;
    return UNKNOWN;
}

bool isOperator(char c) {
    return (c=='+'||c=='-'||c=='*'||c=='/'||c=='('||c==')'||c=='='||c==',');
}





// main lexer
void lex() {
    lexeme = "";
    if (isspace(nextChar)) nextChar = getNonSpaceChar();
    if (isalpha(nextChar) || nextChar == '_') {
        while (isalpha(nextChar) || isdigit(nextChar) || nextChar == '_') {
            addChar(nextChar);
            nextChar = getChar();
        }
        nextToken = lookupKeyword(lexeme);
    }
    else if (isdigit(nextChar)) {
        while (isdigit(nextChar)) {
            addChar(nextChar);
            nextChar = getChar();
        }
        nextToken = INT_LIT;
    }
    else if (isOperator(nextChar)) {
        addChar(nextChar);
        nextToken = lookupOp(lexeme);
        nextChar = getChar();
    }
    else if (infp.eof()) {
        nextToken = ENDFILE;
    }
    else {
        addChar(nextChar);
        nextToken = UNKNOWN;
        nextChar = getChar();
    }

    cout << "Next token: "; prt(nextToken);
    //cout << "  Lexeme: " << lexeme << endl;
}

int main() {
    string filename = "prg2.in";
    infp.open(filename);
    if (!infp) {
        cout << "[ERROR] Cannot open file: " << filename << endl;
        return 1;
    }

    nextChar = getChar();
    lex();

    while (nextToken != ENDFILE) {
        stmt();
    }
    cout << "Total errors: " << errors << endl;
    prt_symbol();
    return 0;
}