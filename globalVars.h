#ifndef GLOBALVARS_H
#define GLOBALVARS_H

#include <string>
#include <fstream>
using namespace std;

const int MAX_SIZE = 100;

enum Tokens {
    INT_LIT, INT_KEYWORD, DECL, VAR, ASSIGN_OP,
    ADD_OP, SUB_OP, MUL_OP, DIV_OP, LEFT_PAREN, 
    RIGHT_PAREN, LETTER, DIGIT, COMMA, A, B, C,
    UNKNOWN, ENDFILE
};

extern string lexeme;  
extern Tokens nextToken; 
extern int errors;       
extern int line;       
extern char nextChar;
extern ifstream infp;

void errMsg(string msg);
void prt(Tokens nt);
void lex();

#endif