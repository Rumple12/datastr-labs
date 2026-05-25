//
// Created by adamr on 2023-05-17.
//

#ifndef DATASTRUKTUR_LABB3_DATA_GENERATOR_H
#define DATASTRUKTUR_LABB3_DATA_GENERATOR_H
#include <vector>
#include <algorithm>
#include <iostream>

#include <stdio.h>
#include <stdlib.h>
#include "Node.h"



std::vector<int>* primeNumbers(int numberOfValues);



std::vector<HashNode*>* hashTable(std::vector<int>* vector);



Node* binarySearchTree(std::vector<int>* vector, int start, int stop);
#endif //DATASTRUKTUR_LABB3_DATA_GENERATOR_H
