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
        network.addEdge(revToIdx[rev.id], sink, maxReviewsPerReviwer);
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
    if (k <= 0) return true;

    int totalRequiredFlow = (int)submissions.size() * minReviewsPerSubmission;

    buildNetwork();
    int baselineFlow = solveMaxFlow();

    cout << "--- Initial Status ---" << endl;
    cout << "Total Reviews Required: " << totalRequiredFlow << endl;
    cout << "Current Reviews Assigned (Baseline): " << baselineFlow << endl;

    vector<Reviewer> fullReviewerList = reviewers;

    if (k == 1) {
        cout << "\n--- RISK ANALYSIS (K=1): Testing Single Reviewer Failures ---" << endl;
        bool allSafe = true;

        for (size_t i = 0; i < fullReviewerList.size(); ++i) {
            int currentId = fullReviewerList[i].id;

            this->reviewers = fullReviewerList;
            reviewers.erase(reviewers.begin() + i);

            buildNetwork();
            int flowWithOneMissing = solveMaxFlow();

            if (flowWithOneMissing < totalRequiredFlow) {
                cout << "[FAILURE] Assignment impossible if Reviewer ID " << currentId << " drops out." << endl;
                cout << "            (Flow would drop to: " << flowWithOneMissing << ")" << endl;
                allSafe = false;
            }
        }
        if (allSafe) cout << "[SUCCESS] The assignment remains reliable even if one reviewer fails." << endl;
    }

    else if (k > 1) {
        cout << "\n--- RISK ANALYSIS (K=" << k << "): Testing Group Failure ---" << endl;

        vector<pair<int, int>> impacts;
        for (size_t i = 0; i < fullReviewerList.size(); ++i) {
            this->reviewers = fullReviewerList;
            reviewers.erase(reviewers.begin() + i);
            buildNetwork();
            impacts.emplace_back(baselineFlow - solveMaxFlow(), (int)i);
        }

        sort(impacts.rbegin(), impacts.rend());

        this->reviewers = fullReviewerList;
        vector<int> removedIds;
        vector<int> indicesToRemove;

        for (int i = 0; i < k && i < (int)impacts.size(); ++i) {
            indicesToRemove.push_back(impacts[i].second);
            removedIds.push_back(fullReviewerList[impacts[i].second].id);
        }

        sort(indicesToRemove.rbegin(), indicesToRemove.rend());
        for (int idx : indicesToRemove) {
            reviewers.erase(reviewers.begin() + idx);
        }

        buildNetwork();
        int groupFlow = solveMaxFlow();

        if (groupFlow < totalRequiredFlow) {
            cout << "[FAILURE] Assignment IMPOSSIBLE if these " << k << " reviewers drop out:" << endl;
            cout << "Reviewer IDs: ";
            for (int id : removedIds) cout << id << " ";
            cout << "\nResulting Flow: " << groupFlow << " (Required: " << totalRequiredFlow << ")" << endl;
        } else {
            cout << "[SUCCESS] The assignment is still possible even without the " << k << " most critical reviewers." << endl;
        }
    }

    this->reviewers = fullReviewerList;
    buildNetwork();
    return true;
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
