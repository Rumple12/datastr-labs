//
// Created by adamr on 2023-04-27.
//

#ifndef DATASTRUKTOR_LABB2_ALGORITHM_H
#define DATASTRUKTOR_LABB2_ALGORITHM_H

#endif //DATASTRUKTOR_LABB2_ALGORITHM_H
#include<vector>


void SelectionSort(std::vector<int>* vector);

void InsertionSort(std::vector<int>* vector);

int partition (std::vector<int>* vector , int low , int high );

void QuickSort(std::vector<int>* vector, int low, int high);

void QuickSort_median_of_3(std::vector<int>* vector , int low , int high);

int binary_search(std::vector<int> *vector, int val, int start, int end);














/*
int QuickSort_median_of_3(std::vector<int>& median_of_3, int low , int high) {

    int pivot = (low + high) / 2;
    if (median_of_3[high] < median_of_3[low])
        std::swap(median_of_3 [low] , median_of_3 [high]);

    if (median_of_3 [pivot] < median_of_3[low]){
        std::swap( median_of_3 [pivot] , median_of_3 [low]);
    }
    return pivot;


}




*/
/*
   // Basfall: Om det finns mindre än två element i intervallet att sortera, är det redan sorterat.
   if (start_index < end_index) {
       // Välj det sista elementet som pivot.
       int pivot = median_of_3[end_index];
       // Sätt vänster pekare till starten av intervallet minus 1.
       int left_ptr = start_index - 1;
       // Loopa igenom hela intervallet, med en höger pekare.
       for (int right_ptr = start_index; right_ptr < end_index; right_ptr++) {
           // Om det högra elementet är mindre än pivot:
           if (median_of_3[right_ptr] < pivot) {
               // Flytta vänster pekare framåt.
               left_ptr++;
               // Byt plats på vänster pekarens element och det högra elementet.
               std::swap(median_of_3[left_ptr], median_of_3[right_ptr]);
           }
       }
       // Byt plats på det element som är direkt till höger om vänster pekare och pivot.
       std::swap(median_of_3[left_ptr + 1], median_of_3[end_index]);
       // Sätt pivot index.
       int pivotIndex = left_ptr + 1;
       // Sortera elementen till vänster om pivot.
       QuickSort_median_of_3(median_of_3, start_index, pivotIndex - 1);
       // Sortera elementen till höger om pivot.
       QuickSort_median_of_3(median_of_3, pivotIndex + 1, end_index);
   }
    */
