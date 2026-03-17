//
// Created by rogerlinux on 3/17/26.
//

#ifndef DA2026_PRJ1_T10_G_GN_PARSER_H
#define DA2026_PRJ1_T10_G_GN_PARSER_H

#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <filesystem>
#include <map>
#include <vector>

using namespace std;

struct Submission {
    int id;
    string title;
    string authors;
    string email;
    int primary;
    int secondary;
};

struct Reviewer {
    int id;
    string name;
    string email;
    int primary;
    int secondary;
};

void readInputFile(string inputFile, vector<Submission>& submissions, vector<Reviewer>& reviewers, map<string, string>& parameters, map<string, string>& controlVars);

#endif //DA2026_PRJ1_T10_G_GN_PARSER_H