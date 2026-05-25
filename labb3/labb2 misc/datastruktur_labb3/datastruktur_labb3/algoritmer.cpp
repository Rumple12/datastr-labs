//
// Created by adamr on 2023-05-17.
//


#include "algoritmer.h"
#include"Node.h"

bool sequential_search(std::vector<int>* vector, int key) {
    //Söker från början till slut
    for (int i = 0; i < vector->size(); i++) {
        if (key == vector->at(i))
            return true;
    }
    return false;
}
bool binary_search(std::vector<int>* vector, int start, int stop, int key) {
    //Om start och stopp inte är samma index
    if (start <= stop) {
        //Get middle index
        int mid = (start + stop) / 2;
        //Om key är lägre än mittvärdet
        //Hämta den första halvan annars andra halvan
        if (key < vector->at(mid))
            binary_search(vector, start, mid - 1, key);
        else if (key > vector->at(mid))
            binary_search(vector, mid + 1, stop, key);
        else
            return true;
    }
    else
        return false;
}

bool binary_tree_search(Node* root, int key) {
    Node* pointer = root;
    while (pointer != nullptr) {
        //Förflytta vänster eller höger beroende på nyckelvärde
        if (key < pointer->data)
            pointer = pointer->left;
        else if (key > pointer->data)
            pointer = pointer->right;
        else
            return true;
    }
    return false;
}

bool hash_table_search(std::vector<HashNode*>* hashTable, int key) {
    int key_pos = key % hashTable->size();//Hämta index för nyckelvärde
    // Gå igenom hashtabellen tills antingen nyckeln hittas eller en tom plats nås
    while (hashTable->at(key_pos) != nullptr) {
        //Om nyckel hittas returnera true
        //else gå igenom hashtabellen
        if (hashTable->at(key_pos)->data == key) // Om nyckeln hittas, returnera true
            return true;

        hashTable->at(key_pos) = hashTable->at(key_pos)->next;  // Flytta till nästa nod i den länkade listan
    }
    return false;
}