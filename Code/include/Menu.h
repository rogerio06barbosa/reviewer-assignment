#ifndef DA2026_PRJ1_T07_G01_MENU_H
#define DA2026_PRJ1_T07_G01_MENU_H

#include "AssignmentNetwork.h"
#include "Parser.h"

#include <string>
#include <iostream>
#include <vector>
#include <map>

using namespace std;

void runInterface();

void runBatch(string inputFile, string outputFile);

void getData(AssignmentNetwork &an);

#endif //DA2026_PRJ1_T07_G01_MENU_H