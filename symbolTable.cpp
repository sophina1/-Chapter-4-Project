#include "symbolTable.h"
#include <iostream>
using namespace std;

item symbolTable[100];
int indexSym = 0;

void add_symbol(string name, int value) {
    symbolTable[indexSym].name = name;
    symbolTable[indexSym].intValue = value;
    indexSym++;
}

bool search_symbol(string lex) {
    for (int i = 0; i < indexSym; i++)
        if (symbolTable[i].name == lex) return true;
    return false;
}

void prt_symbol() {
    cout << "Symbol table:\nName\tValue\n";
    for (int i = 0; i < indexSym; i++)
        cout << symbolTable[i].name << "\t" << symbolTable[i].intValue << endl;
}