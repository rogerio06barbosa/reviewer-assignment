#include "Menu.h"
#include "Parser.h"

#include <iostream>
#include <vector>
#include <unistd.h>

void runBatch(string inputFile, string outputFile) {
    readInputFile(inputFile);
    string outputf = outputFile;
}

void runInterface() {
    int option = -1;
    while (option != 0) {
        sleep(1); //using sleep because the assignment tool menu was showing before the error (when error happened)
        cout << "\n### ASSIGNMENT TOOL MENU ###" << endl;
        cout << "1. Execute program" << endl;
        cout << "0. Exit" << endl;
        cout << "Choose the option number (1-0): ";
        cin >> option;

        if (option == 1) {
            string inputFile;
            cout << "\n### SELECT INPUT FILE PATH (FORMAT: .csv) ###" << endl;
            cin >> inputFile;
            inputFile = "../../" + inputFile;
            readInputFile(inputFile);
        }
    }
}

int main(int argc, char* argv[]) {
    try {
        if (argc == 1) {
            runInterface();
        }
        else if (argv[1] == "-b" && argc == 4) {
            string inputFile = argv[2], outputFile = argv[3];
            runBatch(inputFile, outputFile);
        }
        else {
            cerr << "\nUsage format: " << argv[0] << "-b input.csv output.csv" << endl;
            return 1;
        }
    }
    catch (const exception& e) {
        cerr << "\nError: " << e.what() << endl;
        return 1;
    }

    return 0;
}