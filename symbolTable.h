#ifndef SYMBOLTABLE_H
#define SYMBOLTABLE_H

#include <string>
using namespace std;

struct item {
    string name;
    int intValue;
};

extern item symbolTable[100];
extern int indexSym;

void add_symbol(string name, int value);
bool search_symbol(string lex);
void prt_symbol();

#endif