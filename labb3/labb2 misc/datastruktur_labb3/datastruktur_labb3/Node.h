//
// Created by adamr on 2023-05-17.
//

#ifndef DATASTRUKTUR_LABB3_NODE_H
#define DATASTRUKTUR_LABB3_NODE_H

/// <summary>
/// Node structure for binary tree searches
/// </summary>
struct Node {
    Node(int data) :data(data), left(nullptr), right(nullptr) {};
    int data;
    Node* left;
    Node* right;
};
/// <summary>
/// Hash node structure for hash table searches
/// </summary>
struct HashNode {
    HashNode(int data) :data(data), next(nullptr) {};
    int data;
    HashNode* next;
};



#endif //DATASTRUKTUR_LABB3_NODE_H
