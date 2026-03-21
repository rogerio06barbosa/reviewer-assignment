//
// Created by rogerlinux on 3/17/26.
//

#ifndef DA2026_PRJ1_T07_G01_PARSER_H
#define DA2026_PRJ1_T07_G01_PARSER_H

#include "AssignmentNetwork.h"
#include <string>

using namespace std;

string trim(const string& str);

bool checkCSV_Format(const string &fname);

void readInputFile(string &inputFile, AssignmentNetwork &an);

#endif //DA2026_PRJ1_T07_G01_PARSER_H