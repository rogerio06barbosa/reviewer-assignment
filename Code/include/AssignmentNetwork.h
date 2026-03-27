#ifndef DA2026_PRJ1_T07_G01_ASSIGNMENTNETWORK_H
#define DA2026_PRJ1_T07_G01_ASSIGNMENTNETWORK_H

#include "../data_structures/Graph.h"
#include "../include/EdmondsKarp.h"
#include "DataTypes.h"

using namespace std;

class AssignmentNetwork {
private:
    Graph<int> network;
    vector<Submission> submissions;
    vector<Reviewer> reviewers;
    int assignmentMode;
    int minReviewsPerSubmission, maxReviewsPerReviwer;

public:
    // Load all the data (Submissions, Reviewers, Control and Parameters) to the Assignment Network
    void loadData(const vector<Submission>& sub, const vector<Reviewer>& rev, int minRev, int maxRev, int assignmentMode);

    // Create Assignment Network
    void buildNetwork(int assignmentMode);

    // Solve MaxFlow to optimize Assignment Network Flow
    double solveMaxFlow();

    // Execute Risk Analysis for Assignment Network
    void runRiskAnalysis(int k);

    // Generate all the results to the output.csv file
    void createResults(const string &outputFileName);

    // Getters to allowing access the data
    vector<Submission> getSubmissions();
    vector<Reviewer> getReviewers();
    int getAssignmentMode();
    int getMinReviewsPerSubmission();
    int getMaxReviewsPerReviwer();
};

#endif //DA2026_PRJ1_T07_G01_ASSIGNMENTNETWORK_H