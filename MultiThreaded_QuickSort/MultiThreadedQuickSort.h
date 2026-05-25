//
// Created by Tomasz on 08.11.2025.
//
#ifndef SO_PROJEKT_MULTITHREADEDQUICKSORT_H
#define SO_PROJEKT_MULTITHREADEDQUICKSORT_H

#include <vector>
#include <atomic>

using namespace std;

class MultiThreadedQuickSort
{
private:
    std::vector<int>& arr;
    int maxThreads;
    std::atomic<int> activeThreads = 1;
    void quickSort(int left, int right);
    int partition(int left, int right);

public:
    //Object constructor
    MultiThreadedQuickSort(std::vector<int>& arr, int maxThreads) : arr(arr), maxThreads(maxThreads){};

    //Sort
    void Sort(int left, int right);

};


#endif //SO_PROJEKT_MULTITHREADEDQUICKSORT_H