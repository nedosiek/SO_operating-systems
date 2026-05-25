//
// Created by nedos on 15.11.2025.
//

#include "RandomArray.h"
#include <vector>
#include <random>
using namespace std;


std::vector<int> RandomArray::generateRandomArray(size_t array_size)
{
    vector<int> result(array_size);
    random_device rd;
    mt19937 gen(rd());

    uniform_int_distribution<int> dist(std::numeric_limits<int>::min(),
        std::numeric_limits<int>::max());

    for (int i = 0; i < array_size; i++) {
        result[i] = dist(gen);
    }
    return result;
}