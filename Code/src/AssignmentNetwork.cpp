/**
* @file AssignmentNetwork.cpp
 * @brief Implementação da classe AssignmentNetwork.
 */

#include "../include/AssignmentNetwork.h"
#include <map>
#include <vector>
#include <fstream>

void AssignmentNetwork::loadData(const vector<Submission>& sub, const vector<Reviewer>& rev, int minRev, int maxRev, int primRevExp, int secRevExp,int primSubDom, int secSubDom,int assignmentMode,int risk,const string& outputFile) {
    this->submissions = sub;
    this->reviewers = rev;
    this->minReviewsPerSubmission = minRev;
    this->maxReviewsPerReviewer = maxRev;
    this->primaryReviewerExpertise = primRevExp;
    this->secondaryReviewerExpertise = secRevExp;
    this->primarySubmissionDomain = primSubDom;
    this->secondarySubmissionDomain = secSubDom;
    this->assignmentMode = assignmentMode;
    this->riskAnalysis = risk;
    this->outputFile = outputFile;
}

void AssignmentNetwork::buildNetwork() {
    network.clear();
    idxToSub.clear();
    subToIdx.clear();
    idxToRev.clear();
    revToIdx.clear();
    int source = 0;
    int sink = -1;

    network.addVertex(source);
    network.addVertex(sink);

    int currentIdx = 1;

    for (const auto& sub : submissions) {
        // Map the real submission ID to a unique contiguous graph node ID
        // This prevents graph size explosion if real IDs are very large numbers
        idxToSub[currentIdx] = sub.id;
        subToIdx[sub.id] = currentIdx++;
        network.addVertex(subToIdx[sub.id]);
        // Edge from Source to Submission: Capacity is the minimum reviews required
        network.addEdge(source, subToIdx[sub.id], minReviewsPerSubmission);
    }

    // Map real Reviewer IDs to contiguous Graph Node IDs
    for (const auto& rev : reviewers) {
        idxToRev[currentIdx] = rev.id;
        revToIdx[rev.id] = currentIdx++;
        network.addVertex(revToIdx[rev.id]);
        // Edge from Reviewer to Sink: Capacity is the maximum reviews this reviewer can do
        network.addEdge(revToIdx[rev.id], sink, maxReviewsPerReviewer);
    }

    // Match Submissions to Reviewers based on the selected Assignment Mode
    for (const auto& rev : reviewers) {
        for (const auto& sub : submissions) {
            bool canMatch = false;
            int matchDomain = -1;

            switch (assignmentMode) {
                case 0:
                    // Mode 0: Everyone can review everything (No domain restrictions)
                    canMatch = true;
                    break;
                case 1:
                    // Mode 1: Strict Primary Domain Match Only
                    if ((rev.primary == sub.primary)
                        && (primaryReviewerExpertise != 0)
                        && (primarySubmissionDomain != 0))
                    {
                        canMatch = true;
                        matchDomain = rev.primary;
                    }
                    break;
                case 2:
                    // Mode 2: Reviewer Primary must match Submission Primary OR Secondary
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
                    // Mode 3: Any overlap between Primary/Secondary domains is acceptable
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
                // Create an edge with capacity 1 because a reviewer can only review a specific paper ONCE
                if (matchDomain != -1)
                    network.addEdge(subToIdx[sub.id], revToIdx[rev.id], 1, matchDomain);
                else
                    network.addEdge(subToIdx[sub.id], revToIdx[rev.id], 1);
            }
        }
    }

    for (auto v : network.getVertexSet()) {
        std::vector<Edge<int>*> edges = v->getAdj();

        std::sort(edges.begin(), edges.end(), [](Edge<int>* a, Edge<int>* b) {
            // Ordena pelo ID do destino para a BFS escolher sempre o menor ID primeiro
            return a->getDest()->getInfo() < b->getDest()->getInfo();
        });

        v->setAdj(edges); // Usa o novo setter aqui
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
    if (k == 0) return true;

    failedIds.clear();

    int totalRequiredFlow = (int)submissions.size() * minReviewsPerSubmission;
    vector<Reviewer> fullReviewerList = reviewers;

    if (k == 1) {
        cout << "\n--- Risk Analysis (K=" << k << ") ---" << endl;

        bool overallPossible = true;

        for (size_t i = 0; i < fullReviewerList.size(); ++i) {
            this->reviewers = fullReviewerList;
            int failedId = reviewers[i].id;
            reviewers.erase(reviewers.begin() + i);
            buildNetwork();
            if (solveMaxFlow() < totalRequiredFlow) {
                failedIds.push_back(failedId);
                overallPossible = false;
            }
        }

        this->reviewers = fullReviewerList;
        buildNetwork();

        if (!failedIds.empty())
            cout << failedIds[0];

        for (int i = 1; i < failedIds.size(); i++)
            cout << ", " << failedIds[i];

        cout << endl;

        return overallPossible;
    }
    else if (k > 1) {
        cout << "\n--- Risk Analysis (K=" << k << ") ---" << endl;

        vector<pair<int, int>> impact;
        buildNetwork();
        int baseline = solveMaxFlow();

        for (size_t i = 0; i < fullReviewerList.size(); ++i) {
            this->reviewers = fullReviewerList;
            reviewers.erase(reviewers.begin() + i);
            buildNetwork();
            impact.push_back({baseline - solveMaxFlow(), (int)i});
        }
        sort(impact.rbegin(), impact.rend());

        this->reviewers = fullReviewerList;
        vector<int> criticalGroup;
        vector<int> toRemove;
        for(int i=0; i < k && i < impact.size(); ++i) {
            toRemove.push_back(impact[i].second);
            int cId = fullReviewerList[impact[i].second].id;
            criticalGroup.push_back(cId);
            failedIds.push_back(cId);
        }
        sort(toRemove.rbegin(), toRemove.rend());
        for(int idx : toRemove) reviewers.erase(reviewers.begin() + idx);

        buildNetwork();
        bool possible = solveMaxFlow() >= totalRequiredFlow;

        if (!possible) {
            cout << "[REPORT] Assignment is NOT POSSIBLE if these " << k << " reviewers fail: ";
            for(int id : criticalGroup) cout << id << " ";
            cout << endl;
        } else {
            cout << "[REPORT] Assignment remains possible even without the " << k << " most critical reviewers." << endl;
        }

        this->reviewers = fullReviewerList;
        return possible;
    }

    buildNetwork();
    solveMaxFlow();
    return true;
}

template<typename T>
void AssignmentNetwork::createResults(int totalFlow) {
    if (assignmentMode == 0)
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
        // Track how many reviews this specific submission actually received
        int numberOfReviews = 0;

        // Iterate through all outgoing edges from the Submission node
        for (auto e : v->getAdj()) {
            Vertex<T> *u = e->getDest();
            // If the flow is > 0 and the destination is not the sink, it's a valid match to a Reviewer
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
        // If the number of assigned reviews is less than the minimum required, report the shortage
        if ((minReviewsPerSubmission - numberOfReviewsPerSub[idx]) != 0) {
            if (missRev) {
                fs << "#SubmissionId,Domain,MissingReviews" << endl;
                missRev = false;
            }

            fs << sub.id << ", " << sub.primary << ", " << minReviewsPerSubmission - numberOfReviewsPerSub[idx] << endl;
        }

        idx++;
    }

    if (riskAnalysis > 0) {
        runRiskAnalysis(riskAnalysis);

        fs << "#Risk Analysis: " << riskAnalysis << endl;
        if (!failedIds.empty()) {
            for (size_t i = 0; i < failedIds.size(); ++i) {
                if (i > 0) fs << ", ";
                fs << failedIds[i];
            }
            fs << endl;
        }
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
    return maxReviewsPerReviewer;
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
