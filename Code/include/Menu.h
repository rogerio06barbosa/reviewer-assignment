#ifndef DA2026_PRJ1_T07_G01_MENU_H
#define DA2026_PRJ1_T07_G01_MENU_H

#include "AssignmentNetwork.h"
#include "Parser.h"

#include <string>
#include <iostream>
#include <vector>
#include <map>

using namespace std;

/**
 * @brief Starts the interactive command-line interface.
 */
void runInterface();

/**
 * @brief Executes the program automatically in batch mode.
 * @param inputFile The path to the input CSV file.
 */
void runBatch(string inputFile);

/**
 * @brief Displays the data menu after the input file is successfully loaded.
 * @param an Reference to the AssignmentNetwork containing the loaded data.
 */
void getData(AssignmentNetwork &an);

#endif //DA2026_PRJ1_T07_G01_MENU_H