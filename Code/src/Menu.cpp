#include "../include/Menu.h"

#include <unistd.h>
#include <iomanip>

void runAssignmentNetwork(AssignmentNetwork &an) {
    an.buildNetwork();
    int totalFlow = an.solveMaxFlow();
    an.createResults<int>(totalFlow);
}

void getData(AssignmentNetwork &an, string inputFile) {
    int option = -1;
    while (option != 0) {
        sleep(1); //using sleep because the assignment tool menu was showing before the error (when error happened)
        cout << "\n### DATA MENU ( " << inputFile << " )" << endl;
        cout << "1. Generate results" << endl;
        cout << "2. List Submissions (Articles)" << endl;
        cout << "3. List Reviewers" << endl;
        cout << "4. View Parameters" << endl;
        cout << "5. Run Risk Analysis (Find Critical Reviewers)" << endl;
        cout << "0. Return to Previous Menu" << endl;
        cout << "Choose the option number: ";
        cin >> option;

        switch (option) {
            case (0):
                break;
            case (1): {
                runAssignmentNetwork(an);
                break;
            }
            case (2): {
                cout << "\n--- SUBMISSIONS ---" << endl;
                cout << left << setw(5) << "ID" << setw(35) << "Title" << setw(10) << "P-Dom" << "S-Dom" << endl;
                for (const auto& s : an.getSubmissions()) {
                    string displayTitle = s.title.length() > 30 ? s.title.substr(0, 30) + "..." : s.title;
                    cout << left << setw(5) << s.id
                         << setw(35) << displayTitle
                         << setw(10) << s.primary
                         << (s.secondary != 0 ? to_string(s.secondary) : "-") << endl;
                }
                break;
            }
            case (3): {
                cout << "\n--- REVIEWERS ---" << endl;
                cout << left << setw(5) << "ID" << setw(25) << "Name" << setw(10) << "P-Exp" << "S-Exp" << endl;
                for (const auto& r : an.getReviewers()) {
                    cout << left << setw(5) << r.id
                         << setw(25) << r.name
                         << setw(10) << r.primary
                         << (r.secondary != 0 ? to_string(r.secondary) : "-") << endl;
                }
                break;
            }
            case (4): {
                cout << "\n--- PARAMETERS ---" << endl;
                cout << "Min Reviews per Submission:   " << an.getMinReviewsPerSubmission() << endl;
                cout << "Max Reviews per Reviewer:     " << an.getMaxReviewsPerReviewer() << endl;
                cout << "Primary Reviewer Expertise:   " << an.getPrimaryReviewerExpertise() << endl;
                cout << "Secondary Reviewer Expertise: " << an.getSecondaryReviewerExpertise() << endl;
                cout << "Primary Submission Domain:    " << an.getPrimarySubmissionDomain() << endl;
                cout << "Secondary Submission Domain:  " << an.getSecondarySubmissionDomain() << endl;
                break;
            }
            case (5): {
                int k;
                cout << "Enter the number of top critical reviewers to find (k): ";
                cin >> k;
                cout << "Running Risk Analysis... please wait (this may take a moment)." << endl;
                an.runRiskAnalysis(k);
                break;
            }
            default: {
                cerr << "Invalid Option!" << endl;
            }
        }
    }
}

void runBatch(string inputFile, string outputFile) {
    AssignmentNetwork an;
    readInputFile(inputFile, an, outputFile);
    runAssignmentNetwork(an);
}

void runInterface() {
    int option = -1;
    while (option != 0) {
        sleep(1);
        cout << "\n### ASSIGNMENT TOOL MENU ###" << endl;
        cout << "1. Execute program" << endl;
        cout << "0. Exit" << endl;
        cout << "Choose the option number (1-0): ";
        cin >> option;
        if (option == 1) {
            string inputFile;
            cout << "\n### SELECT INPUT FILE PATH (FORMAT: .csv) ###" << endl;
            cin >> inputFile;
            string originalInputFile = inputFile;
            inputFile = "../../" + inputFile;
            AssignmentNetwork an;

            readInputFile(inputFile, an, "output.csv");

            if (!an.getSubmissions().empty() && !an.getReviewers().empty()) {
                getData(an, originalInputFile);
            }
        }
        else break;
    }
}

int main(int argc, char* argv[]) {
    try {
        if (argc == 1) {
            // No arguments provided: run the interactive terminal UI
            runInterface();
        }
        else if (string(argv[1]) == "-b" && argc == 4) {
            // Batch Mode execution: e.g., ./myProg -b input.csv output.csv
            // Skips the interactive UI and executes directly based on file paths
            string inputFile = argv[2], outputFile = argv[3];
            runBatch(inputFile, outputFile);
        }
        else {
            // Invalid arguments provided
            cerr << "\nUsage format: " << argv[0] << " -b input.csv output.csv" << endl;
            return 1;
        }
    }
    catch (const exception& e) {
        cerr << "Error: " << e.what() << endl;
        return 1;
    }

    return 0;
}