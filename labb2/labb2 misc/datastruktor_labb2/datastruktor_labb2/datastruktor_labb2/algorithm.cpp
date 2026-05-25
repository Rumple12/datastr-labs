//
// Created by adamr on 2023-04-27.
//
#include"algorithm.h"
#include<vector>
#include<algorithm>
#include<iostream>



int partition (std::vector<int>* vector , int low , int high ) {

    int pivot = (*vector)[high]; // Hämta pivotelement
    int left = low; // Sätt pekare till början och slutet av partitionen
    int right = high - 1;
    while (true) {// Partitionera vektorn med pivoten

        while (left <= right && (*vector)[left] <= pivot) {
            // Flytta vänster pekare åt höger tills den hittar ett element som är större eller lika med pivoten
                left++;
            }
            while (right >= left && (*vector)[right] > pivot) {
                // Flytta högerpekaren åt vänster tills den hittar ett element som är mindre eller lika med pivoten
                right--;
            }
        // Om den vänstra pekaren är mindre än eller lika med den högra pekaren, byt ut elementen vid de två positionerna
            if (left >= right) {
                std::swap((*vector)[left], (*vector)[high]);
                return left;

            }
            std::swap((*vector)[left], (*vector) [right]);
            left++;
        }

    }



void QuickSort(std::vector<int>* vector, int low, int high ){

    if (low < high){
        int pivot = (*vector)[high];
        int PIndex = partition(vector, low, high);
        QuickSort(vector, low, PIndex-1);
        QuickSort(vector, PIndex + 1 , high);
    }
}

void QuickSort_median_of_3(std::vector<int>* vector , int low , int high){

    if (low < high) {


        int medianIndex = (low + high) / 2;
        int pivot;
        if ((*vector)[low] <= (*vector)[medianIndex] && (*vector)[low] >= (*vector)[high] || (*vector) [low] >= (*vector)[medianIndex] && (*vector) [low] <=  (*vector)[high] ) {
            std::swap((*vector)[low] , (*vector)[high]);
            pivot = (*vector)[high];
        }
        if ((*vector)[medianIndex] <= (*vector)[high] && (*vector)[medianIndex] >= (*vector)[low] || (*vector)[medianIndex] >= (*vector)[high] && (*vector)[medianIndex] <= (*vector)[low]) {
            std::swap((*vector)[medianIndex] , (*vector)[high]);
            pivot = (*vector)[high];
        }
        if ((*vector)[high] <= (*vector)[medianIndex] && (*vector)[high] >= (*vector)[low] || (*vector)[high] >= (*vector)[medianIndex] && (*vector)[high] <= (*vector)[low] ) {
            pivot = (*vector)[high];
        }
        
        int PIndex = partition(vector, low, high);//Anropa partitionsfunktionen för att partitionera intervallet runt pivotelementet, och lagra det returnerade partitionsindexet i PIndex.

        QuickSort_median_of_3(vector, low, PIndex - 1);
        QuickSort_median_of_3(vector, PIndex + 1, high);
    }

}



void InsertionSort(std::vector<int>* vector) {

    int antalElement = vector->size(); //Hämta antalet element i vektorn.
    int comparison_index;
    int temporary_element;
    // Loopa igenom varje element i vektorn, starta från det andra elementet (index 1).
    for (int i = 1; i < antalElement; i++) {
        comparison_index = i; // Spara undan det nuvarande indexet.
        // Loopa så länge det nuvarande indexet är större än 0 och värdet på det nuvarande indexet är mindre än värdet på föregående index
        while (comparison_index > 0 && vector->at(comparison_index) < vector->at(comparison_index-1)) {
            temporary_element = vector->at(comparison_index); // Spara undan det nuvarande elementet.
            vector->at(comparison_index) = vector->at(comparison_index-1); // Flytta föregående element ett steg framåt i vektorn.
            vector->at(comparison_index-1) = temporary_element; //Sätt det tidigare nuvarande elementet på föregående plats.
            comparison_index--; //Minska nuvarande index med 1.
        }
    }
}

void SelectionSort(std::vector<int>* vector) {
    int antalElement = vector->size(); // Antal element i vektorn
    int min_idx; // Variabel för att hålla index på minsta elementet
    for (int index_yttre = 0; index_yttre < antalElement-1; index_yttre++) { // Yttre loop som går igenom alla element utom det sista
        min_idx = index_yttre; // Sätt minsta element-index till det första elementet i den del av vektorn som inte är sorterad ännu
        for (int index_inne = index_yttre+1; index_inne < antalElement; index_inne++) { // Inre loop som går igenom alla element som inte är sorterade ännu
            if ((*vector)[index_inne] < (*vector)[min_idx]) { // Använd dereferensering för att komma åt elementen i vektorn
                min_idx = index_inne;
            }
        }
        std::swap((*vector)[min_idx], (*vector)[index_yttre]);
    }
}



























/*int binary_search(std::vector<int> *vector, int val, int start, int end) {
    *//* Binary search implementation to find the correct index to insert the value *//*
    if (start >= end) {
        if (vector->at(start) > val) {
            return start;
        }
        else {
            return start + 1;
        }
    }

    int mid = (start + end) / 2;
    if (vector->at(mid) < val) {
        return binary_search(vector, val, mid + 1, end);
    }
    else if (vector->at(mid) > val) {
        return binary_search(vector, val, start, mid - 1);
    }
    else {
        return mid + 1;
    }
}*/

/*
void InsertionSort(std::vector<int>* vector) {
    int antalElement = vector->size(); //Hämta antalet element i vektorn.
    int comparison_index;
    int temporary_element;
    // Loopa igenom varje element i vektorn, starta från det andra elementet (index 1).
    for (int index = 1; index < antalElement; index++) {
        comparison_index = index; // Spara undan det nuvarande indexet.
        // Loopa så länge det nuvarande indexet är större än 0 och värdet på det nuvarande indexet är mindre än värdet på föregående index
        while (comparison_index > 0 && vector->at(comparison_index) < vector->at(comparison_index-1)) {
            temporary_element = vector->at(comparison_index); // Spara undan det nuvarande elementet.
            vector->at(comparison_index) = vector->at(comparison_index-1); // Flytta föregående element ett steg framåt i vektorn.
            vector->at(comparison_index-1) = temporary_element; //Sätt det tidigare nuvarande elementet på föregående plats.
            comparison_index--; //Minska nuvarande index med 1.
        }
    }
}*/


/*  int PIndex = low; //initierar partitionsindexet pIndextill det lägsta indexet för subarrayen som partitioneras.

        for(int i=low; i <= high; i++) {// startar en for-loop som itererar genom subarrayen som partitioneras, från det lägsta indexet lowtill det högsta indexet high.

            if((*vector)[i] <= pivot) {// kontrollerar om det aktuella elementet vid index i är mindre än eller lika med pivotelementet.
                std::swap((*vector)[PIndex], (*vector)[i]); //delar up vector, mindre element till vänster och högre element till höger

                PIndex++; //partitionsindexet för att hålla reda på var nästa element mindre än eller lika med pivoten ska placeras.
            }

        }

        PIndex--;//minskar partitionsindexet för att få det slutliga partitionsindexet.

        return PIndex;

}
*/

/*void QuickSort(std::vector<int>* vector, int low, int high ){

    if (low < high){
        int pivot = (*vector)[high];
        int PIndex = partition(vector, low, high);//Anropa partitionsfunktionen för att partitionera intervallet runt pivotelementet, och lagra det returnerade partitionsindexet i PIndex.
        QuickSort(vector, low, PIndex-1);
        QuickSort(vector, PIndex + 1 , high);
    }
}

void QuickSort_median_of_3(std::vector<int>* vector , int low , int high){

    if (low < high) {


        int medianIndex = (low + high) / 2;
        int pivot;
        if ((*vector)[low] < (*vector)[medianIndex] && (*vector)[low] > (*vector)[high]) {
            pivot = (*vector)[low];
        }
        if ((*vector)[medianIndex] < (*vector)[high] && (*vector)[medianIndex] > (*vector)[low]) {
            pivot = (*vector)[medianIndex];
        }
        if ((*vector)[high] < (*vector)[medianIndex] && (*vector)[high] > (*vector)[low]) {
            pivot = (*vector)[high];
        }
        int PIndex = partition(vector, low, high);//Anropa partitionsfunktionen för att partitionera intervallet runt pivotelementet, och lagra det returnerade partitionsindexet i PIndex.

        QuickSort_median_of_3(vector, low, PIndex - 1);
        QuickSort_median_of_3(vector, PIndex + 1, high);
    }

}*/

/*void SelectionSort(std::vector<int>::iterator first, std::vector<int>::iterator last){

    for (auto it = first; it != last; ++it) {
        auto min_value = std::min_element(it, last);
        std::iter_swap(min_value, it);
    }
}
void insertion_sort(std::vector<int>::iterator first, std::vector<int>::iterator last) {
    // Upper_bound returnerar iterator som pekar på ett större element
    // sedan roterar vi element åt vänster, T.ex. => 0 6 2 => 6 0 2 => 6 2 0
    // until sorted
    for (auto iter = first; iter != last; ++iter) {
        std::rotate(std::upper_bound(first, iter, *iter), iter, iter + 1);
    }
}



void QuickSort(std::vector<int>::iterator first, std::vector<int>::iterator last ){

    if (first < last) {
        auto pivot = last - 1;
        auto partition_index = partition(first, pivot);
        QuickSort(first, partition_index);
        QuickSort(partition_index + 1, last);
    }
}

void QuickSort_median_of_3(std::vector<int>::iterator first, std::vector<int>::iterator last){

    if (std::distance(first, last) > 1) {

        auto low = first;
        auto high = last - 1;
        auto median = first + (std::distance(first, last) / 2);

        int pivot;
        if (*low < *median && *low > *high) {
            pivot = *low;
        }
        if (*median < *high && *median > *low) {
            pivot = *median;
        }
        if (*high < *median && *high > *low) {
            pivot = *high;
        }

        auto PIndex = partition(first, last, [pivot](const int& element) {return element < pivot;});

        QuickSort_median_of_3(first, PIndex);
        QuickSort_median_of_3(PIndex + 1, last);
    }
}*/



