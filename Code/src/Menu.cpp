#include "../include/Menu.h"

#include <unistd.h>
#include <iomanip>

void runBatch(string inputFile, string outputFile) {
    AssignmentNetwork an;
    readInputFile(inputFile, an);
    an.buildNetwork(an.getAssignmentMode());
}

void getData(AssignmentNetwork &an) {
    int option = -1;
    while (option != 0) {
        sleep(1); //using sleep because the assignment tool menu was showing before the error (when error happened)
        cout << "\n### INFO MENU (DATA LOADED) ###" << endl;
        cout << "1. List Submissions (Articles)" << endl;
        cout << "2. List Reviewers" << endl;
        cout << "3. View Parameters" << endl;
        cout << "0. Return to Previous Menu" << endl;
        cout << "Choose the option number: ";
        cin >> option;

        if (option == 1) {
            cout << "\n--- SUBMISSIONS ---" << endl;
            cout << left << setw(5) << "ID" << setw(35) << "Title" << setw(10) << "P-Dom" << "S-Dom" << endl;
            for (const auto& s : an.getSubmissions()) {
                string displayTitle = s.title.length() > 30 ? s.title.substr(0, 30) + "..." : s.title;
                cout << left << setw(5) << s.id
                     << setw(35) << displayTitle
                     << setw(10) << s.primary
                     << (s.secondary != 0 ? to_string(s.secondary) : "-") << endl;
            }
        }
        else if (option == 2) {
            cout << "\n--- REVIEWERS ---" << endl;
            cout << left << setw(5) << "ID" << setw(25) << "Name" << setw(10) << "P-Exp" << "S-Exp" << endl;
            for (const auto& r : an.getReviewers()) {
                cout << left << setw(5) << r.id
                     << setw(25) << r.name
                     << setw(10) << r.primary
                     << (r.secondary != 0 ? to_string(r.secondary) : "-") << endl;
            }
        }
        else if (option == 3) {
            cout << "\n--- CURRENT PARAMETERS ---" << endl;
            cout << "Min Reviews per Submission: " << an.getMinReviewsPerSubmission() << endl;
            cout << "Max Reviews per Reviewer:   " << an.getMaxReviewsPerReviwer() << endl;
            cout << "Assignment Mode (0 to 3):   " << an.getAssignmentMode() << endl;
        }
        else if (option != 0) {
            cout << "Invalid Option!" << endl;
        }
    }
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
            inputFile = "../../" + inputFile;
            AssignmentNetwork an;

            readInputFile(inputFile, an);

            if (!an.getSubmissions().empty() && !an.getReviewers().empty()) {
                getData(an);
            }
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
        cerr << "Error: " << e.what() << endl;
        return 1;
    }
    return 0;
}