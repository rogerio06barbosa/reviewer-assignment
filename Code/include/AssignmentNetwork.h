#ifndef DA2026_PRJ1_T07_G01_ASSIGNMENTNETWORK_H
#define DA2026_PRJ1_T07_G01_ASSIGNMENTNETWORK_H

#include "../data_structures/Graph.h"
#include "../include/EdmondsKarp.h"
#include "DataTypes.h"
#include "map"

using namespace std;

class AssignmentNetwork {
private:
    Graph<int> network;

    map<int, int> subToIdx;
    map<int, int> revToIdx;
    map<int, int> idxToSub;
    map<int, int> idxToRev;

    vector<Submission> submissions;
    vector<Reviewer> reviewers;
    vector<int> failedIds;
    int minReviewsPerSubmission, maxReviewsPerReviewer;
    int primaryReviewerExpertise, secondaryReviewerExpertise;
    int primarySubmissionDomain, secondarySubmissionDomain;

    int riskAnalysis;
    int assignmentMode;
    string outputFile;
public:
    // Load all the data (Submissions, Reviewers, Control and Parameters) to the Assignment Network
    void loadData(const vector<Submission>& sub,
                const vector<Reviewer>& rev,
                int minRev,
                int maxRev,
                int primRevExp,
                int secRevExp,
                int primSubDom,
                int secSubDom,
                int assignmentMode,
                int risk,
                string outputFile
                );

    // Create Assignment Network
    void buildNetwork();

    // Solve MaxFlow to optimize Assignment Network Flow
    int solveMaxFlow();

    // Execute Risk Analysis for Assignment Network
    bool runRiskAnalysis(int k);

    // Generate all the results to the output.csv file
    template <typename T>
    void createResults(int totalFlow);

    // Getters to allowing access the data
    vector<Submission> getSubmissions();
    vector<Reviewer> getReviewers();

    int getMinReviewsPerSubmission();
    int getMaxReviewsPerReviewer();
    int getPrimaryReviewerExpertise();
    int getSecondaryReviewerExpertise();
    int getPrimarySubmissionDomain();
    int getSecondarySubmissionDomain();

    int getRiskAnalysis();
    int getAssignmentMode();
    string getOutputFileName();
};

#endif //DA2026_PRJ1_T07_G01_ASSIGNMENTNETWORK_H