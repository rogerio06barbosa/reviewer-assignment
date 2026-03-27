#include "../include/AssignmentNetwork.h"

void AssignmentNetwork::loadData(const vector<Submission>& sub, const vector<Reviewer>& rev, int minRev, int maxRev, int assignmentMode) {
    this->submissions = sub;
    this->reviewers = rev;
    this->minReviewsPerSubmission = minRev;
    this->maxReviewsPerReviwer = maxRev;
    this->assignmentMode = assignmentMode;
}

void AssignmentNetwork::buildNetwork(int assignmentMode) {
    switch (assignmentMode) {
        case 0:

            break;
        case 1:
            break;
        case 2:
            break;
        case 3:
            break;
        default:
            cerr << "Invalid Generate Assignment Parameter: " << assignmentMode << endl;
    }
}

int AssignmentNetwork::solveMaxFlow() {

    return 0;
}

/*
void AssignmentNetwork::runRiskAnalysis(int k) {

}

void AssignmentNetwork::createResults(const string &outputFileName) {

}
*/

vector<Submission> AssignmentNetwork::getSubmissions() {
    return submissions;
}

vector<Reviewer> AssignmentNetwork::getReviewers() {
    return reviewers;
}

int AssignmentNetwork::getAssignmentMode() {
    return assignmentMode;
}

int AssignmentNetwork::getMinReviewsPerSubmission() {
    return minReviewsPerSubmission;
}

int AssignmentNetwork::getMaxReviewsPerReviwer() {
    return maxReviewsPerReviwer;
}
