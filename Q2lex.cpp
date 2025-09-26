// Q2 Tokenizer
#include "Q2bnf.h"
#include <iostream>
#include <cctype> //really?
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

Tokens lookupOp(const string& lx) {
    if (lx == "a") return A;
    if (lx == "b") return B;
    if (lx == "c") return C;
    return UNKNOWN;
}

void lex() {
    lexeme = "";
    if (isspace(nextChar)) nextChar = getNonSpaceChar();

    if (nextChar == 'a' || nextChar == 'b' || nextChar == 'c') {
        addChar(nextChar);
        nextToken = lookupOp(lexeme);
        nextChar = getChar();
    } else if (infp.eof()) nextToken = ENDFILE;
    else {
        addChar(nextChar);
        nextToken = UNKNOWN;
        nextChar = getChar();
    }

    cout << "Next token: "; prt(nextToken);
}

int main() {
    string filename = "prg3.in";
    infp.open(filename);
    if (!infp) {
        cout << "Cannot open file\n";
        return 1;
    }

    nextChar = getChar();
    lex();
    while (nextToken != ENDFILE) {
        S();
        if (nextToken != ENDFILE) lex();
    }
    cout << "Total errors: " << errors << endl;
    return 0;
}