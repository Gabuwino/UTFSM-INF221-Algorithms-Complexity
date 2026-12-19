#include <iostream>
#include <vector>
#include <fstream>
#include <chrono>
#include <map>
#include <string>
#include <cmath>
#include "algorithms/insertionsort.cpp"
#include "algorithms/mergesort.cpp"
#include "algorithms/quicksort.cpp"
#include "algorithms/pandasort.cpp"
#include "algorithms/sort.cpp"

using namespace std;
using namespace chrono;

vector<int> generateRandomVector(int n) {
    vector<int> v(n);
    for(int i = 0; i < n; ++i) v[i] = rand() % 100000;
    return v;
}

int measureSorting(void(*sortFunc)(vector<int>&), vector<int> data) {
    vector<int> arr = data;
    auto start = high_resolution_clock::now();
    sortFunc(arr);
    auto end = high_resolution_clock::now();
    return duration_cast<microseconds>(end - start).count();
}

int main() {
    srand(time(nullptr));

    vector<int> sizes = {100, 1000, 10000, 50000, 100000}; // Casos de prueba
    map<string, vector<int>> results;
    map<string, size_t> memories;

    for(int n : sizes) {
        vector<int> data = generateRandomVector(n);

        results["InsertionSort"].push_back(measureSorting(insertionSort, data));
        results["MergeSort"].push_back(measureSorting([](vector<int>& arr){ mergeSort(arr,0,arr.size()-1); }, data));
        results["QuickSort"].push_back(measureSorting([](vector<int>& arr){ quickSort(arr,0,arr.size()-1); }, data));
        results["PandaSort"].push_back(measureSorting([](vector<int>& arr){ arr = sortArray(arr); }, data));
        results["StdSort"].push_back(measureSorting(stdSort, data));

        // Memoria aproximada (solo una vez)
        memories["InsertionSort"] = 1;
        memories["MergeSort"] = sizes.back() * sizeof(int);
        memories["QuickSort"] = log2(sizes.back());
        memories["PandaSort"] = sizes.back() * sizeof(int);
        memories["StdSort"] = log2(sizes.back());
    }

    // Guardar CSV
    ofstream outFile("data/measurements/results.csv");
    outFile << "algorithm";
    for(int n : sizes) outFile << ",t" << n;
    outFile << ",memory\n";

    for(auto &entry : results) {
        outFile << entry.first;
        for(int t : entry.second) outFile << "," << t << "us";
        outFile << "," << memories[entry.first] << "B\n";
    }

    cout << "Mediciones de sorting completadas." << endl;
    outFile.close();
    return 0;
}
