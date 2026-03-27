#include "../include/AssignmentNetwork.h"
#include "EdmondsKarp.cpp"
#include <map>
#include <queue>
#include <limits>
#include <algorithm>

void AssignmentNetwork::loadData(const vector<Submission>& sub, const vector<Reviewer>& rev, int minRev, int maxRev, int assignmentMode) {
    this->submissions = sub;
    this->reviewers = rev;
    this->minReviewsPerSubmission = minRev;
    this->maxReviewsPerReviwer = maxRev;
    this->assignmentMode = assignmentMode;
}

void AssignmentNetwork::buildNetwork(int assignmentMode) {
    int source = 0;
    int sink = -1;

    network.addVertex(source);
    network.addVertex(sink);

    for (const auto& rev : reviewers) {
        network.addVertex(rev.id);
        network.addEdge(source, rev.id, maxReviewsPerReviwer);
    }

    for (const auto& sub : submissions) {
        network.addVertex(sub.id);
        network.addEdge(sub.id, sink, minReviewsPerSubmission);
    }

    for (const auto& rev : reviewers) {
        for (const auto& sub : submissions) {
            bool canMatch = false;

            switch (assignmentMode) {
                case 0:
                    canMatch = true;
                    break;
                case 1:
                    if (rev.primary == sub.primary) canMatch = true;
                    break;

                case 2:
                    if (rev.primary == sub.primary || (sub.secondary != 0 && rev.primary == sub.secondary))
                        canMatch = true;
                    break;

                case 3:
                    if (rev.primary == sub.primary ||
                       (sub.secondary != 0 && rev.primary == sub.secondary) ||
                       (rev.secondary != 0 && rev.secondary == sub.primary) ||
                       (rev.secondary != 0 && sub.secondary != 0 && rev.secondary == sub.secondary)) {
                        canMatch = true;
                    }
                    break;
            }

            if (canMatch) {
                // A reviewer can only review a specific paper once (capacity 1)
                network.addEdge(rev.id, sub.id, 1);
            }
        }
    }
}

int AssignmentNetwork::solveMaxFlow() {
    int sourceID = 0;
    int sinkID = -1;

    edmondsKarp(&network, sourceID, sinkID);

    int totalFlow = 0;
    Vertex<int>* s = network.findVertex(sourceID);
    if (s != nullptr) {
        for (auto e : s->getAdj()) {
            totalFlow += (int)e->getFlow();
        }
    }

    return totalFlow;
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
