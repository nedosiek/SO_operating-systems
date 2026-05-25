//
// Created by Tomasz on 08.11.2025.
//

#include <thread>
#include <vector>
#include <random>
#include "MultiThreadedQuickSort.h"

#include <future>
#include <iostream>

using namespace std;

void MultiThreadedQuickSort::Sort(int left, int right)
{
    quickSort(left, right);
}

int MultiThreadedQuickSort::partition(int left, int right)
{
    int pivot = arr[right];
    int i = left-1;

    for (int j = left; j < right; j++)
    {
        if (arr[j] < pivot)
        {
            i++;
            swap(arr[i], arr[j]);
        }
    }
    swap(arr[i+1], arr[right]);
    return i+1;
}

void MultiThreadedQuickSort::quickSort(int left, int right)
{
    if (left >= right) return;

    int pivotIndex = partition(left, right);
    bool spThread = (activeThreads.load() < maxThreads);

    if (spThread)
    {
        activeThreads++;
        thread t([this, left, pivotIndex]()
        {
            quickSort(left, pivotIndex-1);
            activeThreads--;
        });
        quickSort(pivotIndex+1, right);
        t.join();
    } else
    {
        quickSort(left, pivotIndex-1);
        quickSort(pivotIndex+1, right);
    }
}
