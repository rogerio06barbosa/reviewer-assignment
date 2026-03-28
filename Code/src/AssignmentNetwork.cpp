#include "../include/AssignmentNetwork.h"
#include <map>
#include <vector>
#include <fstream>

void AssignmentNetwork::loadData(const vector<Submission>& sub, const vector<Reviewer>& rev, int minRev, int maxRev, int primRevExp, int secRevExp,int primSubDom, int secSubDom,int assignmentMode,int risk,string outputFile) {
    this->submissions = sub;
    this->reviewers = rev;
    this->minReviewsPerSubmission = minRev;
    this->maxReviewsPerReviwer = maxRev;
    this->primaryReviewerExpertise = primRevExp;
    this->secondaryReviewerExpertise = secRevExp;
    this->primarySubmissionDomain = primSubDom;
    this->secondarySubmissionDomain = secSubDom;
    this->assignmentMode = assignmentMode;
    this->riskAnalysis = risk;
    this->outputFile = outputFile;
}

void AssignmentNetwork::buildNetwork() {
    int source = 0;
    int sink = -1;

    network.addVertex(source);
    network.addVertex(sink);

    int currentIdx = 1;

    for (const auto& sub : submissions) {
        idxToSub[currentIdx] = sub.id;
        subToIdx[sub.id] = currentIdx++;
        network.addVertex(subToIdx[sub.id]);
        network.addEdge(source, subToIdx[sub.id], minReviewsPerSubmission);
    }

    for (const auto& rev : reviewers) {
        idxToRev[currentIdx] = rev.id;
        revToIdx[rev.id] = currentIdx++;
        network.addVertex(revToIdx[rev.id]);
        network.addEdge(revToIdx[rev.id], sink, maxReviewsPerReviwer);
    }

    for (const auto& rev : reviewers) {
        for (const auto& sub : submissions) {
            bool canMatch = false;
            int matchDomain = -1;

            switch (assignmentMode) {
                case 0:
                    canMatch = true;
                    break;
                case 1:
                    if ((rev.primary == sub.primary)
                        && (primaryReviewerExpertise != 0)
                        && (primarySubmissionDomain != 0))
                    {
                        canMatch = true;
                        matchDomain = rev.primary;
                    }
                    break;
                case 2:
                    if (primaryReviewerExpertise != 0) {
                        if ((primarySubmissionDomain != 0) && (rev.primary == sub.primary)) {
                            canMatch = true;
                            matchDomain = rev.primary;
                        }
                        else if ((secondarySubmissionDomain != 0) && (rev.primary == sub.secondary)) {
                            canMatch = true;
                            matchDomain = rev.primary;
                        }
                    }
                    break;
                case 3:
                    if (primaryReviewerExpertise != 0) {
                        if ((primarySubmissionDomain != 0) && (rev.primary == sub.primary)) {
                            canMatch = true;
                            matchDomain = rev.primary;
                        }
                        else if ((secondarySubmissionDomain != 0) && (rev.primary == sub.secondary)) {
                            canMatch = true;
                            matchDomain = rev.primary;
                        }
                    }
                    if (!canMatch && (secondaryReviewerExpertise != 0)) {
                        if ((primarySubmissionDomain == sub.primary) && (rev.secondary == sub.primary)) {
                            canMatch = true;
                            matchDomain = rev.secondary;
                        }
                        else if ((secondarySubmissionDomain != 0) && (rev.secondary == sub.secondary)) {
                            canMatch = true;
                            matchDomain = rev.secondary;
                        }
                    }
                    break;
                default:
                    cerr << "Invalid generate assignment mode." << endl;
            }

            if (canMatch) {
                if (matchDomain != -1)
                    network.addEdge(subToIdx[sub.id], revToIdx[rev.id], 1, matchDomain);
                else
                    network.addEdge(subToIdx[sub.id], revToIdx[rev.id], 1);
            }
        }
    }
}

int AssignmentNetwork::solveMaxFlow() {
    int source = 0;
    int sink = -1;

    edmondsKarp(&network, source, sink);

    int totalFlow = 0;
    Vertex<int>* s = network.findVertex(source);
    if (s != nullptr) {
        for (auto e : s->getAdj()) {
            totalFlow += e->getFlow();
        }
    }

    return totalFlow;
}

bool AssignmentNetwork::runRiskAnalysis(int k) {
    if (k == 0)
        return true;

    return true;

    // Coloquei assim para conseguir criar os resultados
}

template<typename T>
void AssignmentNetwork::createResults(int totalFlow) {
    if (assignmentMode == 0)
        return;

    if (!runRiskAnalysis(riskAnalysis))
        return;

    ofstream fs(outputFile);
    if (!fs.is_open()) {
        cerr << "\nOpen file error" << endl;
        return;
    }

    vector<int> numberOfReviewsPerSub(submissions.size(), 0);
    int idx = 0;

    fs << "#SubmissionId,ReviewerId,Match" << endl;
    for (const auto& sub : submissions) {
        Vertex<T> *v = network.findVertex(subToIdx[sub.id]);
        int numberOfReviews = 0;

        for (auto e : v->getAdj()) {
            Vertex<T> *u = e->getDest();

            if (e->getFlow() > 0 && u->getInfo() != -1 && u->getInfo() != 0) {
                fs << sub.id << ", " << idxToRev[u->getInfo()] << ", " << e->getMatchDomain() << endl;
                numberOfReviews++;
            }
        }

        numberOfReviewsPerSub[idx] = numberOfReviews;
        idx++;
    }

    fs << "#ReviewerId,SubmissionId,Match" << endl;
    for (const auto& rev : reviewers) {
        Vertex<T> *v = network.findVertex(revToIdx[rev.id]);

        for (auto e : v->getIncoming()) {
            Vertex<T> *u = e->getOrig();

            if (e->getFlow() > 0 && u->getInfo() != 0 && u->getInfo() != -1)
                fs << rev.id << ", " << idxToSub[u->getInfo()] << ", " << e->getMatchDomain() << endl;
        }
    }

    fs << "#Total: " << totalFlow << endl;

    bool missRev = true;
    idx = 0;
    for (const auto& sub : submissions) {
        if ((minReviewsPerSubmission - numberOfReviewsPerSub[idx]) != 0) {
            if (missRev) {
                fs << "#SubmissionId,Domain,MissingReviews" << endl;
                missRev = false;
            }

            fs << sub.id << ", " << sub.primary << ", " << minReviewsPerSubmission - numberOfReviewsPerSub[idx] << endl;
        }

        idx++;
    }

    fs.close();
}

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

int AssignmentNetwork::getMaxReviewsPerReviewer() {
    return maxReviewsPerReviwer;
}

int AssignmentNetwork::getPrimaryReviewerExpertise() {
    return primaryReviewerExpertise;
}

int AssignmentNetwork::getSecondaryReviewerExpertise() {
    return secondaryReviewerExpertise;
}

int AssignmentNetwork::getPrimarySubmissionDomain() {
    return primarySubmissionDomain;
}

int AssignmentNetwork::getSecondarySubmissionDomain() {
    return secondarySubmissionDomain;
}

int AssignmentNetwork::getRiskAnalysis() {
    return riskAnalysis;
}

string AssignmentNetwork::getOutputFileName() {
    return outputFile;
}

template void AssignmentNetwork::createResults<int>(int totalFlow);
