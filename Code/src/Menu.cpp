#include "../include/Menu.h"

#include <unistd.h>

void runBatch(string inputFile, string outputFile) {
    AssignmentNetwork an;
    readInputFile(inputFile, an);
    an.buildNetwork(an.getAssignmentMode());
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
            AssignmentNetwork an;
            readInputFile(inputFile, an);
        }
    }
}

/*
void runInfo(vector<Submission> &submissions, vector<Reviewer> &reviewers, map<string, string> &parameters) {
    int option = -1;
    while (option != 0) {
        sleep(1); //using sleep because the assignment tool menu was showing before the error (when error happened)
        cout << "\n### INFO MENU ###" << endl;
        cout << "1. Submissions" << endl;
        cout << "2. Reviewers" << endl;
        cout << "3. Parameters" << endl;
        cout << "0. Exit" << endl;
        cout << "Choose the option number: ";
        cin >> option;

        if (option == 1) {
            for (auto s : submissions) {
                cout << "\nSubmissions: " << endl;
                cout << "id:";
                string title;
                string authors;
                string email;
                int primary;
                int secondary;
            }
        }

    }

}
*/

int main(int argc, char* argv[]) {
    try {
        if (argc == 1) {
            runInterface();
        }
        else if (string(argv[1]) == "-b" && argc == 4) {
            string inputFile = argv[2], outputFile = argv[3];
            runBatch(inputFile, outputFile);
        }
        else {
            cerr << "\nUsage format: " << argv[0] << " -b input.csv output.csv" << endl;
            return 1;
        }
    }
    catch (const exception& e) {
        cerr << "\nError: " << e.what() << endl;
        return 1;
    }

    return 0;
}