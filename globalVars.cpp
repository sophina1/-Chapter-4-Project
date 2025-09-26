#include "globalVars.h"
#include <iostream>
using namespace std;

string lexeme = "";
Tokens nextToken;
int errors = 0;
int line = 1;
ifstream infp;
char nextChar = ' ';

void errMsg(string msg) {
    cout << "Error at line " << line << ": " << msg << endl;
    errors++;
}

void prt(Tokens nt) {
    switch(nt) {
        case INT_KEYWORD: cout << "<INT_KEYWORD>"; break;
        case INT_LIT:     cout << "<INT_LIT>"; break;
        case VAR:         cout << "<VAR>"; break;
        case ASSIGN_OP:   cout << "<ASSIGN>"; break;
        case ADD_OP:      cout << "<ADD_OP>"; break;
        case SUB_OP:      cout << "<SUB_OP>"; break;
        case MUL_OP:      cout << "<MUL_OP>"; break;
        case DIV_OP:      cout << "<DIV_OP>"; break;
        case LEFT_PAREN:  cout << "<LEFT_PAREN>"; break;
        case RIGHT_PAREN: cout << "<RIGHT_PAREN>"; break;
        case COMMA:       cout << "<COMMA>"; break;
        case ENDFILE:     cout << "<ENDFILE>"; break;
        case A:           cout << "<A>"; break;
        case B:           cout << "<B>"; break;
        case C:           cout << "<C>"; break;
        default:          cout << "<UNKNOWN>"; break;
    }
    cout << "  Lexeme: " << lexeme << endl;
}