#ifndef DA2026_PRJ1_T07_G01_ASSIGNMENTNETWORK_H
#define DA2026_PRJ1_T07_G01_ASSIGNMENTNETWORK_H

#include "../data_structures/Graph.h"
#include "../include/EdmondsKarp.h"
#include "DataTypes.h"
#include "map"

using namespace std;

/**
 * @brief Represents the main network for assigning submissions to reviewers.
 * * This class handles the construction of the flow network, executes the
 * max-flow algorithm, and runs the risk analysis.
 */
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
    /**
      * @brief Loads all parsed data into the Assignment Network.
      * @param sub Vector of submissions.
      * @param rev Vector of reviewers.
      * @param minRev Minimum reviews per submission.
      * @param maxRev Maximum reviews per reviewer.
      * @param primRevExp Primary reviewer expertise.
      * @param secRevExp Secondary reviewer expertise.
      * @param primSubDom Primary submission domain.
      * @param secSubDom Secondary submission domain.
      * @param assignmentMode The selected mode of assignment (0-3).
      * @param risk The risk analysis mode.
      * @param outputFile The chosen name for the output file.
      * @complexity O(S + R) where S is the number of submissions and R is the number of reviewers.
      */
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
                const string& outputFile
                );

    /**
     * @brief Builds the flow network graph based on loaded data.
     * Also populates the internal ID mappings (subToIdx, revToIdx, etc.).
     * @complexity O(R * S), where R is the number of reviewers and S is the number of submissions. In the worst case, every reviewer is compared to every submission.
     */
    void buildNetwork();

    /**
     * @brief Solves the Maximum Flow problem to optimize the Assignment Network Flow.
     * @return The total flow achieved (total number of assigned reviews).
     * @complexity O(V * E^2), where V is the number of vertices and E is the number of valid edges in the network.
     */
    int solveMaxFlow();

    /**
     * @brief Executes the Risk Analysis for the Assignment Network.
     * @param k The number of reviewers to fail simultaneously.
     * @return True if the assignment is still possible, False otherwise.
     * @complexity O(R * V * E^2) when k=1, as it runs the Max-Flow algorithm R times (once for each reviewer).
     */
    bool runRiskAnalysis(int k);

    /**
     * @brief Generates all the results to the output file.
     * @param totalFlow The calculated total flow.
     * @complexity O(R + E), iterating through the graph to find edges with flow > 0.
     */
    template <typename T>
    void createResults(int totalFlow);

    /** @brief Gets the list of submissions. @return Vector of submissions. */
    vector<Submission> getSubmissions();

    /** @brief Gets the list of reviewers. @return Vector of reviewers. */
    vector<Reviewer> getReviewers();

    /** @brief Gets minimum reviews per submission. @return Minimum reviews. */
    int getMinReviewsPerSubmission();

    /** @brief Gets maximum reviews per reviewer. @return Maximum reviews. */
    int getMaxReviewsPerReviewer();

    /** @brief Gets primary reviewer expertise. @return The parameter value. */
    int getPrimaryReviewerExpertise();

    /** @brief Gets secondary reviewer expertise. @return The parameter value. */
    int getSecondaryReviewerExpertise();

    /** @brief Gets primary submission domain. @return The parameter value. */
    int getPrimarySubmissionDomain();

    /** @brief Gets secondary submission domain. @return The parameter value. */
    int getSecondarySubmissionDomain();

    /** @brief Gets the active risk analysis level. @return The risk level. */
    int getRiskAnalysis();

    /** @brief Gets the current assignment mode. @return Assignment mode (0-3). */
    int getAssignmentMode();

    /** @brief Gets the output file name. @return The file name string. */
    string getOutputFileName();
};

#endif //DA2026_PRJ1_T07_G01_ASSIGNMENTNETWORK_H