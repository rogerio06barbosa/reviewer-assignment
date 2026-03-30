#include "../include/Parser.h"
#include "../include/AssignmentNetwork.h"

#include <sstream>
#include <iostream>
#include <filesystem>
#include <fstream>
#include <map>

using namespace std;

enum class ParseState { NONE, SUBMISSIONS, REVIEWERS, PARAMETERS, CONTROL };

string trim(const string& str) {
    size_t first = str.find_first_not_of(" \t\r\n\"");
    if (string::npos == first) return "";
    size_t last = str.find_last_not_of(" \t\r\n\"");
    return str.substr(first, (last - first + 1));
}

bool checkCSV_Format(const string &fname) {
    if (fname.length() >= 4) {
        return (fname.substr(fname.length() - 4) == ".csv");
    }
    return false;
}

void readInputFile(const string &inputFile, AssignmentNetwork &an, const string &outputFile, int mode) {
    if (!checkCSV_Format(inputFile)) {
        cerr << "\nInvalid format" << endl;
        return;
    }

    ifstream fs(inputFile);
    if (!fs.is_open()) {
        cerr << "\nOpen file error" << endl;
        return;
    }

    vector<Submission> submissions;
    vector<Reviewer> reviewers;
    map<string, string> parameters;
    map<string, string> controlVars;
    ParseState state = ParseState::NONE;
    string line;
    while (getline(fs, line)) {
        string trimmedLine = trim(line);
        if (trimmedLine.empty()) continue;

        if (trimmedLine == "#Submissions") { state = ParseState::SUBMISSIONS; continue; }
        if (trimmedLine == "#Reviewers") { state = ParseState::REVIEWERS; continue; }
        if (trimmedLine == "#Parameters") { state = ParseState::PARAMETERS; continue; }
        if (trimmedLine == "#Control") { state = ParseState::CONTROL; continue; }

        // State Machine: Detect section headers (starting with '#') and change parsing mode
        if (trimmedLine == "#" || trimmedLine.rfind("#Id", 0) == 0 || trimmedLine.rfind("# ", 0) == 0) continue;

        stringstream ss(line);
        string token;
        vector<string> tokens;

        while (getline(ss, token, ',')) {
            tokens.push_back(trim(token));
        }

        try {
            // Parse based on the current active state
            if (state == ParseState::SUBMISSIONS && tokens.size() >= 5) {
                Submission sub;
                sub.id = stoi(tokens[0]);
                sub.title = tokens[1];
                sub.authors = tokens[2];
                sub.email = tokens[3];
                sub.primary = stoi(tokens[4]);
                // Ternary operator to safely handle optional secondary domain column
                sub.secondary = (tokens.size() > 5 && !tokens[5].empty()) ? stoi(tokens[5]) : 0;
                submissions.push_back(sub);
            }
            else if (state == ParseState::REVIEWERS && tokens.size() >= 4) {
                Reviewer rev;
                rev.id = stoi(tokens[0]);
                rev.name = tokens[1];
                rev.email = tokens[2];
                rev.primary = stoi(tokens[3]);
                // ... similar optional secondary domain check ...
                rev.secondary = (tokens.size() > 4 && !tokens[4].empty()) ? stoi(tokens[4]) : 0;
                reviewers.push_back(rev);
            }
            else if (state == ParseState::PARAMETERS && tokens.size() == 2) {
                parameters[tokens[0]] = tokens[1];
            }
            else if (state == ParseState::CONTROL && tokens.size() == 2) {
                controlVars[tokens[0]] = tokens[1];
            }
        } catch (const invalid_argument& e) {
            cerr << "Warning: Could not parse integers in line: " << trimmedLine << endl;
        }
    }

    string outName;
    if (mode == 0) {
        outName = outputFile;
    }
    else {
        outName = "../Results/" + outputFile;
        if (controlVars.count("OutputFileName") && !controlVars["OutputFileName"].empty())
            outName = "../Results/" + controlVars["OutputFileName"];
    }

    an.loadData(submissions,
                reviewers,
                stoi(parameters["MinReviewsPerSubmission"]),
                stoi(parameters["MaxReviewsPerReviewer"]),
                stoi(parameters["PrimaryReviewerExpertise"]),
                stoi(parameters["SecondaryReviewerExpertise"]),
                stoi(parameters["PrimarySubmissionDomain"]),
                stoi(parameters["SecondarySubmissionDomain"]),
                stoi(controlVars["GenerateAssignments"]),
                stoi(controlVars["RiskAnalysis"]),
                outName
                );

	fs.close();
}