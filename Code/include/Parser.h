//
// Created by rogerlinux on 3/17/26.
//

#ifndef DA2026_PRJ1_T07_G01_PARSER_H
#define DA2026_PRJ1_T07_G01_PARSER_H

#include "AssignmentNetwork.h"
#include <string>

using namespace std;

/**
 * @brief Trims leading and trailing whitespace and quotes from a string.
 * @param str The string to be trimmed.
 * @return The trimmed string.
 */
string trim(const string& str);

/**
 * @brief Checks if the provided file name has a valid .csv extension.
 * @param fname The file name to check.
 * @return True if the file ends in .csv, false otherwise.
 */
bool checkCSV_Format(const string &fname);

/**
 * @brief Reads the input file and extracts Submissions, Reviewers, Parameters, and Control settings.
 * @param inputFile The path to the CSV input file to be read.
 * @param an Reference to the AssignmentNetwork object that will store the parsed data.
 * @param outputFile The name of the output file.
 * @complexity O(L), where L is the total number of lines in the input file. String splitting and insertions take an amortized O(1) time per line.
 */
void readInputFile(const string &inputFile, AssignmentNetwork &an, const string &outputFile, int mode);

#endif //DA2026_PRJ1_T07_G01_PARSER_H