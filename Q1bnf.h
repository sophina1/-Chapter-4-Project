#ifndef Q1BNF_H
#define Q1BNF_H

#include "globalVars.h"
#include "symbolTable.h"
#include <cstdlib>
#include <string>

void expr();
void term();
void factor();
void assign();
void initializeVar();
void intVar();
void declaration();
void stmt();

#endif