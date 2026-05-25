#include <iostream>
#include "MultiThreadedQuickSort.h"
#include "RandomArray.h"
#include <vector>
#include <fstream>
#include <chrono>
using namespace std;

int main(int argc, char* argv[]) {
    int repeats = 1;
    int threads = 2;
    int array_size = 100;
    cout << "Przyklad uruchomienia:\n.\\SO_Projekt.exe <ilosc pomiarow> <ilosc watkow> <rozmiar tablicy>" << endl;

    if (argc>=2) repeats = stoi(argv[1]);
    if (argc>=3) threads = stoi(argv[2]);
    if (argc>=4) array_size = stoi(argv[3]);

    string filename = "test_thr"+to_string(threads) +
        "_arr" + to_string(array_size) + ".txt";
    ofstream fout;
    fout.open("../tests/"+filename);

    for (int r=1; r<=repeats; r++)
    {
        vector<int> arr = RandomArray::generateRandomArray(array_size);

        MultiThreadedQuickSort m(arr, threads);
        auto start = chrono::high_resolution_clock::now();
        m.Sort(0, arr.size()-1);

        auto end = chrono::high_resolution_clock::now();
        auto duration = chrono::duration_cast<chrono::milliseconds>(end - start);
        //for (int i=0; i<arr.size(); i++) cout << arr[i] << " ";
        //cout << duration.count() << "ms" << endl;
        fout << duration.count() <<"\n";
    }
    fout.close();
    cout << "Done!" << endl;

    return 0;
}