#include "../include/AssignmentNetwork.h"
#include <map>
#include <vector>
#include <fstream>

void AssignmentNetwork::loadData(const vector<Submission>& sub, const vector<Reviewer>& rev, int minRev, int maxRev, int primRevExp, int secRevExp,int primSubDom, int secSubDom,int assignmentMode,int risk,string outputFile) {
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
        network.addEdge(revToIdx[rev.id], sink, maxReviewsPerReviewer);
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

    if (riskAnalysis > 0)
        fs << "#Risk Analysis: " << riskAnalysis << endl;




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
