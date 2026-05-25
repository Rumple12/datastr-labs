//
// Created by adamr on 2023-05-17.
//

#ifndef DATASTRUKTUR_LABB3_OUTPUT_H
#define DATASTRUKTUR_LABB3_OUTPUT_H

#include <vector>
#include <numeric>
#include <cmath>
#include <algorithm>
#include <fstream>

/*
Du har två alternativ för att åstadkomma det:
1. Spara samtliga datapunkter från programmet. Metod,N, tidsåtgång, se-rie. Du behöver då efterbehandla mätserierna.
2. Spara medelvärdet och standardavvikelsen för varje mätpunkt. Du behöveräven spara antal mätningar och annan relevant data.
Exempel på 2. https://gyazo.com/f78ddaa9e47b1cfe88620fceb8a92838
*/

/// <summary>
/// Clears file from data with given filename
/// </summary>
/// <param name="filename"></param>
void clearFiles(std::vector<std::string> fileNames);

/// <summary>
/// Writes given output to given filename
/// </summary>
/// <param name="filename"></param>
/// <param name="output"></param>
void write(std::string filename, std::string output);

#endif //DATASTRUKTUR_LABB3_OUTPUT_H
