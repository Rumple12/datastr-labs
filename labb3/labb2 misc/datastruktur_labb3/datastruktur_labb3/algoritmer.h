//
// Created by adamr on 2023-05-17.
//

#ifndef DATASTRUKTUR_LABB3_ALGORITMER_H
#define DATASTRUKTUR_LABB3_ALGORITMER_H



#include <vector>
#include "Data_generator.h"


bool sequential_search(std::vector<int>* vector, int key);



bool binary_search(std::vector<int>* vector, int start, int stop, int key);



bool binary_tree_search(Node* root, int key);



bool hash_table_search(std::vector<HashNode*>* hashTable, int key);




#endif //DATASTRUKTUR_LABB3_ALGORITMER_H
