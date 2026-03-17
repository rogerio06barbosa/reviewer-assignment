#include "Parser.h"
#include <iostream>
#include <string>

bool checkCSV_Format(const string &fname) {
    filesystem::path fpath(fname);
    return fpath.extension() == ".csv";
}

void readInputFile(string inputFile) {
    if (!checkCSV_Format(inputFile)) {
        cerr << "\nInvalid format" << endl;
        return;
    }

    ifstream fs(inputFile);
    if (!fs.is_open()) {
        cerr << "\nOpen file error" << endl;
        return;
    }

    string line;
    int countLines = 0;
    while (getline(fs, line)) {
        countLines++;
    }

	fs.close();
}