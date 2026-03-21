#ifndef DA2026_PRJ1_T10_G_GN_MENU_H
#define DA2026_PRJ1_T10_G_GN_MENU_H

#include "Parser.h"

#include <string>
#include <iostream>
#include <vector>
#include <map>

using namespace std;

void runInterface();

void runBatch(string inputFile, string outputFile);

void runInfo(vector<Submission> &submissions, vector<Reviewer> &reviewers, map<string, string> &parameters);

#endif //DA2026_PRJ1_T10_G_GN_MENU_H