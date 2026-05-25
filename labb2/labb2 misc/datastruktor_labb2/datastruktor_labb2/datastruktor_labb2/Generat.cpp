//
// Created by adamr on 2023-05-01.
//
#include "Generat.h"


void random(std::vector<int>& data)
{
    srand(time(NULL));
    std::generate(data.begin(), data.end(), std::rand);
}

void constant(std::vector<int>& data)
{
    srand(1);
    int val = rand() % 100;
    std::generate(data.begin(), data.end(), [&val]() { return val; });

}

void increasing(std::vector<int>& data)
{
    int val = 1;
    for (std::vector<int>::iterator It = data.begin(); It != data.end(); It++) {
        *It = val++;
    }
}

/*
std::vector<int> DataGenerator::GetAscendingData(int min, int amount){
    std::vector<int> data;

    //Iterating and adding increasing numbers in the back of the vector to get a Descending Vector
    for (int i = 0; i < amount; i++)
    {
        data.push_back(min+i);
    }

    return data;
}
*/



void decreasing(std::vector<int>& data)
{
    int val = INT_MAX;
    for (std::vector<int>::iterator It = data.begin(); It != data.end(); It++) {
        *It = val--;
    }
}